#include "Anm2Parser.h"
#include <fstream>
#include <sstream>
#include <stack>
#include <cctype>

namespace Anm2 {

static std::string trim(const std::string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, (last - first + 1));
}

bool Parser::parseXmlTree(const std::string& xml, XmlElement& root) {
    size_t pos = 0;
    size_t len = xml.length();
    std::stack<XmlElement*> elementStack;
    bool rootFound = false;

    while (pos < len) {
        size_t tagStart = xml.find('<', pos);
        if (tagStart == std::string::npos) break;

        // Check for comment <!-- ... -->
        if (tagStart + 3 < len && xml.substr(tagStart, 4) == "<!--") {
            size_t commentEnd = xml.find("-->", tagStart + 4);
            if (commentEnd == std::string::npos) break;
            pos = commentEnd + 3;
            continue;
        }

        // Check for XML declaration <?xml ... ?> or DOCTYPE
        if (tagStart + 1 < len && (xml[tagStart + 1] == '?' || xml[tagStart + 1] == '!')) {
            size_t declEnd = xml.find('>', tagStart);
            if (declEnd == std::string::npos) break;
            pos = declEnd + 1;
            continue;
        }

        size_t tagEnd = xml.find('>', tagStart);
        if (tagEnd == std::string::npos) break;

        std::string tagContent = xml.substr(tagStart + 1, tagEnd - tagStart - 1);
        pos = tagEnd + 1;

        tagContent = trim(tagContent);
        if (tagContent.empty()) continue;

        // Closing tag </tag>
        if (tagContent[0] == '/') {
            if (!elementStack.empty()) {
                elementStack.pop();
            }
            continue;
        }

        // Self-closing tag <tag attr="val" />
        bool selfClosing = false;
        if (!tagContent.empty() && tagContent.back() == '/') {
            selfClosing = true;
            tagContent = trim(tagContent.substr(0, tagContent.length() - 1));
        }

        // Parse tag name and attributes
        XmlElement elem;
        size_t spacePos = tagContent.find_first_of(" \t\r\n");
        if (spacePos == std::string::npos) {
            elem.tag = tagContent;
        } else {
            elem.tag = tagContent.substr(0, spacePos);
            std::string attrStr = tagContent.substr(spacePos + 1);

            size_t aPos = 0;
            size_t aLen = attrStr.length();
            while (aPos < aLen) {
                while (aPos < aLen && isspace(static_cast<unsigned char>(attrStr[aPos]))) ++aPos;
                if (aPos >= aLen) break;

                size_t eqPos = attrStr.find('=', aPos);
                if (eqPos == std::string::npos) break;

                std::string attrName = trim(attrStr.substr(aPos, eqPos - aPos));
                size_t quoteStart = attrStr.find_first_of("\"'", eqPos + 1);
                if (quoteStart == std::string::npos) break;

                char quoteChar = attrStr[quoteStart];
                size_t quoteEnd = attrStr.find(quoteChar, quoteStart + 1);
                if (quoteEnd == std::string::npos) break;

                std::string attrVal = attrStr.substr(quoteStart + 1, quoteEnd - quoteStart - 1);
                elem.attributes[attrName] = attrVal;

                aPos = quoteEnd + 1;
            }
        }

        if (!rootFound) {
            root = elem;
            rootFound = true;
            if (!selfClosing) {
                elementStack.push(&root);
            }
        } else {
            if (!elementStack.empty()) {
                XmlElement* parent = elementStack.top();
                parent->children.push_back(elem);
                if (!selfClosing) {
                    elementStack.push(&parent->children.back());
                }
            }
        }
    }

    return rootFound;
}

Frame Parser::parseFrame(const XmlElement& elem) {
    Frame f;
    f.xPosition = elem.getFloatAttr("XPosition", 0.0f);
    f.yPosition = elem.getFloatAttr("YPosition", 0.0f);
    f.xPivot = elem.getFloatAttr("XPivot", 0.0f);
    f.yPivot = elem.getFloatAttr("YPivot", 0.0f);
    f.xCrop = elem.getIntAttr("XCrop", 0);
    f.yCrop = elem.getIntAttr("YCrop", 0);
    f.width = elem.getIntAttr("Width", 0);
    f.height = elem.getIntAttr("Height", 0);
    f.xScale = elem.getFloatAttr("XScale", 100.0f);
    f.yScale = elem.getFloatAttr("YScale", 100.0f);
    f.delay = elem.getIntAttr("Delay", 1);
    f.visible = elem.getBoolAttr("Visible", true);
    f.redTint = static_cast<uint8_t>(elem.getIntAttr("RedTint", 255));
    f.greenTint = static_cast<uint8_t>(elem.getIntAttr("GreenTint", 255));
    f.blueTint = static_cast<uint8_t>(elem.getIntAttr("BlueTint", 255));
    f.alphaTint = static_cast<uint8_t>(elem.getIntAttr("AlphaTint", 255));
    f.redOffset = static_cast<int16_t>(elem.getIntAttr("RedOffset", 0));
    f.greenOffset = static_cast<int16_t>(elem.getIntAttr("GreenOffset", 0));
    f.blueOffset = static_cast<int16_t>(elem.getIntAttr("BlueOffset", 0));
    f.rotation = elem.getFloatAttr("Rotation", 0.0f);
    f.interpolated = elem.getBoolAttr("Interpolated", false);
    return f;
}

void Parser::populateActor(const XmlElement& root, AnimatedActor& outActor) {
    for (const auto& child : root.children) {
        if (child.tag == "Info") {
            outActor.info.createdBy = child.getAttr("CreatedBy", "robot");
            outActor.info.createdOn = child.getAttr("CreatedOn", "");
            outActor.info.fps = child.getFloatAttr("Fps", 30.0f);
            outActor.info.version = child.getIntAttr("Version", 104);
        } else if (child.tag == "Content") {
            for (const auto& contentChild : child.children) {
                if (contentChild.tag == "Spritesheets") {
                    for (const auto& sheetElem : contentChild.children) {
                        if (sheetElem.tag == "Spritesheet") {
                            Spritesheet sheet;
                            sheet.id = sheetElem.getIntAttr("Id", 0);
                            sheet.path = sheetElem.getAttr("Path", "");
                            outActor.spritesheets.push_back(sheet);
                        }
                    }
                } else if (contentChild.tag == "Layers") {
                    for (const auto& layerElem : contentChild.children) {
                        if (layerElem.tag == "Layer") {
                            Layer layer;
                            layer.id = layerElem.getIntAttr("Id", 0);
                            layer.name = layerElem.getAttr("Name", "");
                            layer.spritesheetId = layerElem.getIntAttr("SpritesheetId", 0);
                            outActor.layers.push_back(layer);
                        }
                    }
                } else if (contentChild.tag == "Nulls") {
                    for (const auto& nullElem : contentChild.children) {
                        if (nullElem.tag == "Null") {
                            Null n;
                            n.id = nullElem.getIntAttr("Id", 0);
                            n.name = nullElem.getAttr("Name", "");
                            outActor.nulls.push_back(n);
                        }
                    }
                } else if (contentChild.tag == "Events") {
                    for (const auto& eventElem : contentChild.children) {
                        if (eventElem.tag == "Event") {
                            Event e;
                            e.id = eventElem.getIntAttr("Id", 0);
                            e.name = eventElem.getAttr("Name", "");
                            outActor.events.push_back(e);
                        }
                    }
                }
            }
        } else if (child.tag == "Animations") {
            outActor.defaultAnimation = child.getAttr("DefaultAnimation", "Idle");
            for (const auto& animElem : child.children) {
                if (animElem.tag == "Animation") {
                    Animation anim;
                    anim.name = animElem.getAttr("Name", "Idle");
                    anim.frameNum = animElem.getIntAttr("FrameNum", 1);
                    anim.loop = animElem.getBoolAttr("Loop", true);

                    for (const auto& animPart : animElem.children) {
                        if (animPart.tag == "RootAnimation") {
                            for (const auto& fElem : animPart.children) {
                                if (fElem.tag == "Frame") {
                                    anim.rootAnimation.frames.push_back(parseFrame(fElem));
                                }
                            }
                        } else if (animPart.tag == "LayerAnimations") {
                            for (const auto& laElem : animPart.children) {
                                if (laElem.tag == "LayerAnimation") {
                                    LayerAnimation la;
                                    la.layerId = laElem.getIntAttr("LayerId", 0);
                                    la.visible = laElem.getBoolAttr("Visible", true);
                                    for (const auto& fElem : laElem.children) {
                                        if (fElem.tag == "Frame") {
                                            la.frames.push_back(parseFrame(fElem));
                                        }
                                    }
                                    anim.layerAnimations.push_back(la);
                                }
                            }
                        } else if (animPart.tag == "Triggers") {
                            for (const auto& trigElem : animPart.children) {
                                if (trigElem.tag == "Trigger") {
                                    Trigger trig;
                                    trig.eventId = trigElem.getIntAttr("EventId", 0);
                                    trig.frame = trigElem.getIntAttr("Frame", 0);
                                    anim.triggers.push_back(trig);
                                }
                            }
                        }
                    }
                    outActor.animations.push_back(anim);
                }
            }
        }
    }
}

bool Parser::parseString(const std::string& xmlContent, AnimatedActor& outActor) {
    XmlElement root;
    if (!parseXmlTree(xmlContent, root)) {
        return false;
    }
    if (root.tag != "AnimatedActor") {
        return false;
    }
    populateActor(root, outActor);
    return true;
}

bool Parser::parseFile(const std::string& filePath, AnimatedActor& outActor) {
    std::ifstream file(filePath);
    if (!file.is_open()) return false;

    std::stringstream buffer;
    buffer << file.rdbuf();
    return parseString(buffer.str(), outActor);
}

} // namespace Anm2
