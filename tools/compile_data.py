import json
import math
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
DATA_DIR = ROOT / "assets/data"
BUILD_FILE = ROOT / "wowcubeapp-build.json"
OUT_DIR = ROOT / "src" / "generated"

IDENTIFIER = re.compile(r"^[a-z][a-z0-9_]*$")
COLOR = re.compile(r"^#([0-9A-Fa-f]{6}|[0-9A-Fa-f]{8})$")
INT_MIN = -2147483648
INT_MAX = 2147483647
UINT_MAX = 4294967295
NUMERIC = ("int", "uint", "float")
PASCAL = re.compile(r"^[A-Z][A-Za-z0-9]*$")
RESERVED_IDS = {"none", "count"}
MAX_LIST = 64

TYPES = {
    "int": "a 32-bit integer",
    "uint": "an integer from 0 to 4294967295",
    "float": "a number",
    "color": "a color string like #RRGGBB or #AARRGGBB",
    "bool": "true or false",
    "string": "a non-empty string",
    "asset": "a non-empty string",
    "ref": "a non-empty string",
}

KEYWORDS = set("""
alignas alignof and asm auto bool break case catch char class const constexpr continue default delete do double
else enum explicit export extern false float for friend goto if inline int long mutable namespace new noexcept
not nullptr operator or private protected public register return short signed sizeof static struct switch
template this throw true try typedef typename union unsigned using virtual void volatile while xor
""".split())


class Report:
    def __init__(self):
        self.errors = []

    def add(self, where, message):
        self.errors.append(f"{where}: {message}")

    def ok(self):
        return len(self.errors) == 0


class Context:
    def __init__(self, aliases):
        self.aliases = aliases
        self.ids = {}
        self.schemas = {}


def is_int(value):
    return isinstance(value, int) and not isinstance(value, bool)


def is_number(value):
    return isinstance(value, (int, float)) and not isinstance(value, bool) and math.isfinite(value)


def is_name(value):
    return isinstance(value, str) and IDENTIFIER.match(value) is not None and value not in KEYWORDS


def pascal(name):
    return "".join(part.capitalize() for part in name.split("_"))


def load_json(path, report):
    try:
        with open(path, "r", encoding="utf-8") as file:
            return json.load(file)
    except json.JSONDecodeError as error:
        report.add(path.name, f"invalid JSON ({error})")
    except OSError as error:
        report.add(path.name, f"cannot read file ({error})")
    return None


def load_image_aliases(report):
    if not BUILD_FILE.exists():
        print(f"warning: {BUILD_FILE.name} not found, skipping asset checks")
        return None

    build = load_json(BUILD_FILE, report)

    if build is None:
        return None

    return {asset.get("alias") for asset in build.get("imageAssets", [])}


def entry_paths(folder):
    return sorted(path for path in folder.glob("*.json") if path.name != "schema.json")


def discover(report):
    folders = []

    if DATA_DIR.is_dir():
        for folder in sorted(DATA_DIR.iterdir()):
            if folder.is_dir() and (folder / "schema.json").exists():
                folders.append(folder)

    if len(folders) == 0:
        report.add("data", f"no registries found, expected folders containing a schema.json inside {DATA_DIR}")

    return folders


def collect_ids(folders, ctx, report):
    for folder in folders:
        valid = set()

        if not is_name(folder.name):
            report.add(folder.name, "folder name must be a lowercase identifier")

        for path in entry_paths(folder):
            if not is_name(path.stem) or path.stem in RESERVED_IDS:
                report.add(f"{folder.name}/{path.name}", "file name must be a lowercase identifier and not 'none', 'count' or a C++ keyword")
            else:
                valid.add(path.stem)

        ctx.ids[folder.name] = valid


def check_value(value, spec, ctx, where, label, report):
    kind = spec["type"]

    if kind == "int":
        valid = is_int(value) and INT_MIN <= value <= INT_MAX
    elif kind == "uint":
        valid = is_int(value) and 0 <= value <= UINT_MAX
    elif kind == "float":
        valid = is_number(value)
    elif kind == "color":
        valid = isinstance(value, str) and COLOR.match(value) is not None
    elif kind == "bool":
        valid = isinstance(value, bool)
    else:
        valid = isinstance(value, str) and value != ""

    if not valid:
        report.add(where, f"'{label}' must be {TYPES[kind]}")
        return False

    if kind in NUMERIC:
        if "min" in spec and value < spec["min"]:
            report.add(where, f"'{label}' must be at least {spec['min']}")
            return False
        if "max" in spec and value > spec["max"]:
            report.add(where, f"'{label}' must be at most {spec['max']}")
            return False

    if kind == "asset" and ctx.aliases is not None and value not in ctx.aliases:
        report.add(where, f"'{label}' is '{value}', which is not an alias in {BUILD_FILE.name} imageAssets")
        return False

    if kind == "ref":
        known = ctx.ids[spec["registry"]]
        if value not in known:
            report.add(where, f"'{label}' refers to unknown {spec['registry']} id '{value}' (known: {', '.join(sorted(known))})")
            return False

    return True


def check_spec(field, spec, ctx, where, report):
    label = f"field '{field}'"

    if not is_name(field):
        report.add(where, f"{label}: name must be lowercase snake_case and not a C++ keyword")
        return False

    if not isinstance(spec, dict) or spec.get("type") not in TYPES:
        report.add(where, f"{label}: 'type' must be one of {', '.join(TYPES)}")
        return False

    kind = spec["type"]
    valid = True

    if kind == "ref" and spec.get("registry") not in ctx.ids:
        report.add(where, f"{label}: 'registry' must name one of {', '.join(sorted(ctx.ids))}")
        valid = False

    if "list" in spec and (not is_int(spec["list"]) or not 1 <= spec["list"] <= MAX_LIST):
        report.add(where, f"{label}: 'list' must be an integer from 1 to {MAX_LIST}")
        valid = False

    for bound in ("min", "max"):
        if bound in spec and (kind not in NUMERIC or not is_number(spec[bound])):
            report.add(where, f"{label}: '{bound}' needs a number and a numeric type")
            valid = False

    if "default" in spec:
        if "list" in spec or kind == "ref":
            report.add(where, f"{label}: lists and refs cannot have a default")
            valid = False
        elif valid and not check_value(spec["default"], spec, ctx, where, f"{field} default", report):
            valid = False

    return valid


def read_schema(folder, ctx, report):
    where = f"{folder.name}/schema.json"
    schema = load_json(folder / "schema.json", report)

    if schema is None:
        return None

    if not isinstance(schema, dict):
        report.add(where, "top level must be an object")
        return None

    valid = True

    for key, default in (("cpp_name", None), ("id_enum", None), ("namespace", "Data")):
        value = schema.get(key, default)

        if not isinstance(value, str) or PASCAL.match(value) is None:
            report.add(where, f"'{key}' must be a PascalCase name")
            valid = False
        else:
            schema[key] = value

    fields = schema.get("fields")

    if not isinstance(fields, dict) or len(fields) == 0:
        report.add(where, "'fields' must be a non-empty object")
        return None

    for field, spec in fields.items():
        if not check_spec(field, spec, ctx, where, report):
            valid = False

    return schema if valid else None


def read_entry(registry_name, schema, path, ctx, report):
    where = f"{registry_name}/{path.name}"
    data = load_json(path, report)

    if data is None:
        return None

    if not isinstance(data, dict):
        report.add(where, "top level must be an object")
        return None

    fields = schema["fields"]
    values = {}
    valid = True

    for field, spec in fields.items():
        is_list = "list" in spec

        if field not in data:
            if is_list:
                values[field] = []
            elif "default" in spec:
                values[field] = spec["default"]
            else:
                report.add(where, f"missing field '{field}'")
                valid = False
            continue

        value = data[field]
        values[field] = value

        if is_list:
            if not isinstance(value, list):
                report.add(where, f"'{field}' must be a list")
                valid = False
            elif len(value) > spec["list"]:
                report.add(where, f"'{field}' holds at most {spec['list']} items, found {len(value)}")
                valid = False
            else:
                for index, item in enumerate(value):
                    if not check_value(item, spec, ctx, where, f"{field}[{index}]", report):
                        valid = False
        elif not check_value(value, spec, ctx, where, field, report):
            valid = False

    for field in data:
        if field not in fields:
            report.add(where, f"unknown field '{field}' (known: {', '.join(fields)})")
            valid = False

    return values if valid else None


def cpp_type(spec, ctx):
    kind = spec["type"]

    if kind == "ref":
        target = ctx.schemas[spec["registry"]]
        return f"{target['namespace']}::{target['id_enum']}"

    return {
        "int": "int",
        "uint": "uint32_t",
        "float": "float",
        "bool": "bool",
        "color": "uint32_t",
        "string": "const char *",
        "asset": "const char *",
    }[kind]


def declare(ctype, name):
    return f"{ctype}{name}" if ctype.endswith("*") else f"{ctype} {name}"


def float_text(value):
    text = repr(float(value))

    if "." not in text and "e" not in text:
        text += ".0"

    return text + "f"


def literal(value, spec, ctx):
    kind = spec["type"]

    if kind == "int":
        return str(value)
    if kind == "uint":
        return f"{value}u"
    if kind == "color":
        digits = value[1:].upper()
        return f"0xFF{digits}u" if len(digits) == 6 else f"0x{digits}u"
    if kind == "float":
        return float_text(value)
    if kind == "bool":
        return "true" if value else "false"
    if kind == "ref":
        return f"{cpp_type(spec, ctx)}::{value}"

    return json.dumps(value)


def padding(spec, ctx):
    kind = spec["type"]

    if kind == "ref":
        return f"{cpp_type(spec, ctx)}::none"
    if kind in ("string", "asset"):
        return '""'
    if kind == "float":
        return "0.0f"
    if kind == "bool":
        return "false"
    if kind in ("uint", "color"):
        return "0u"

    return "0"


def enum_block(name, ids):
    lines = [f"    enum class {name} : int", "    {", "        none = -1,"]

    for index, entry_id in enumerate(ids):
        lines.append(f"        {entry_id} = {index},")

    lines.append(f"        count = {len(ids)}")
    lines.append("    };")
    return "\n".join(lines)


def ids_header(registries):
    lines = ["#pragma once", ""]

    for registry in registries:
        schema = registry["schema"]
        lines += [f"namespace {schema['namespace']}", "{", enum_block(schema["id_enum"], registry["ids"]), "}", ""]

    return "\n".join(lines)


def registry_header(registry, ctx):
    schema = registry["schema"]
    name = schema["cpp_name"]
    count = len(registry["entries"])

    lines = [
        "#pragma once",
        "",
        "#include <cstdint>",
        "",
        '#include "DataIds.h"',
        "",
        f"namespace {schema['namespace']}",
        "{",
        f"    constexpr int k{name}Count = {count};",
        "",
        f"    struct {name}",
        "    {",
    ]

    for field, spec in schema["fields"].items():
        ctype = cpp_type(spec, ctx)

        if "list" in spec:
            lines.append(f"        int {field}_count;")
            lines.append(f"        {declare(ctype, field)}[{spec['list']}];")
        else:
            lines.append(f"        {declare(ctype, field)};")

    lines.append("    };")

    if count > 0:
        lines += [
            "",
            f"    extern const {name} k{name}s[k{name}Count];",
            "",
            f"    inline const {name} &Get{name}({schema['id_enum']} id)",
            "    {",
            f"        return k{name}s[(int) id];",
            "    }",
        ]

    lines += ["}", ""]
    return "\n".join(lines)


def registry_source(registry, ctx):
    schema = registry["schema"]
    name = schema["cpp_name"]
    rows = []

    for entry_id, values in registry["entries"]:
        parts = []

        for field, spec in schema["fields"].items():
            value = values[field]

            if "list" in spec:
                items = [literal(item, spec, ctx) for item in value]
                items += [padding(spec, ctx)] * (spec["list"] - len(items))
                parts.append(str(len(value)))
                parts.append("{" + ", ".join(items) + "}")
            else:
                parts.append(literal(value, spec, ctx))

        rows.append("        {" + ", ".join(parts) + "}")

    return "\n".join([
        f'#include "{pascal(registry["name"])}Data.h"',
        "",
        f"namespace {schema['namespace']}",
        "{",
        f"    const {name} k{name}s[k{name}Count] =",
        "    {",
        ",\n".join(rows),
        "    };",
        "}",
        "",
    ])


def is_generated_name(name):
    return name == "DataIds.h" or name.endswith("Data.h") or name.endswith("Data.cpp")


def write_if_changed(path, text):
    if path.exists() and path.read_text(encoding="utf-8") == text:
        return False

    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(text, encoding="utf-8", newline="\n")
    return True


def write_all(files):
    changed = 0

    for name, text in files.items():
        if write_if_changed(OUT_DIR / name, text):
            changed += 1

    if OUT_DIR.is_dir():
        for path in OUT_DIR.iterdir():
            if is_generated_name(path.name) and path.name not in files:
                path.unlink()
                changed += 1

    return changed


def check_unique_names(schemas, report):
    seen = {}

    for registry_name, schema in schemas.items():
        for key in ("cpp_name", "id_enum"):
            token = (schema["namespace"], schema[key])

            if token in seen:
                report.add(f"{registry_name}/schema.json", f"'{key}' {schema[key]} is already used by {seen[token]}")
            else:
                seen[token] = registry_name


def build_registries(folders, ctx, report):
    schemas = {}

    for folder in folders:
        schema = read_schema(folder, ctx, report)

        if schema is not None:
            schemas[folder.name] = schema

    check_unique_names(schemas, report)
    ctx.schemas = schemas
    registries = []

    for folder in folders:
        if folder.name not in schemas:
            continue

        entries = []

        for path in entry_paths(folder):
            if path.stem not in ctx.ids[folder.name]:
                continue

            values = read_entry(folder.name, schemas[folder.name], path, ctx, report)

            if values is not None:
                entries.append((path.stem, values))

        registries.append({
            "name": folder.name,
            "schema": schemas[folder.name],
            "entries": entries,
            "ids": [entry_id for entry_id, _ in entries],
        })

    return registries


def main():
    report = Report()
    ctx = Context(load_image_aliases(report))
    folders = discover(report)

    collect_ids(folders, ctx, report)
    registries = build_registries(folders, ctx, report)

    if not report.ok():
        for error in report.errors:
            print(f"error: {error}")
        print(f"CompileData failed with {len(report.errors)} error(s), nothing was written")
        return 1

    files = {"DataIds.h": ids_header(registries)}

    for registry in registries:
        base = pascal(registry["name"]) + "Data"
        files[base + ".h"] = registry_header(registry, ctx)

        if len(registry["entries"]) > 0:
            files[base + ".cpp"] = registry_source(registry, ctx)

        print(f"{registry['name']}: {len(registry['entries'])} entries")

    changed = write_all(files)
    print(f"{len(files)} files generated, {changed} changed")
    return 0


if __name__ == "__main__":
    sys.exit(main())