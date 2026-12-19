#pragma once

#include "Anm2Data.h"
#include <string>
#include <map>

namespace Anm2 {

class Parser {
public:
    // Parses an .anm2 XML string directly into an AnimatedActor
    static bool parseString(const std::string& xmlContent, AnimatedActor& outActor);

    // Parses an .anm2 file from disk
    static bool parseFile(const std::string& filePath, AnimatedActor& outActor);

private:
    struct XmlElement {
        std::string tag;
        std::map<std::string, std::string> attributes;
        std::vector<XmlElement> children;
        std::string text;

        std::string getAttr(const std::string& key, const std::string& defaultVal = "") const {
            auto it = attributes.find(key);
            if (it != attributes.end()) return it->second;
            return defaultVal;
        }

        int getIntAttr(const std::string& key, int defaultVal = 0) const {
            auto it = attributes.find(key);
            if (it != attributes.end()) {
                try {
                    return std::stoi(it->second);
                } catch (...) {}
            }
            return defaultVal;
        }

        float getFloatAttr(const std::string& key, float defaultVal = 0.0f) const {
            auto it = attributes.find(key);
            if (it != attributes.end()) {
                try {
                    return std::stof(it->second);
                } catch (...) {}
            }
            return defaultVal;
        }

        bool getBoolAttr(const std::string& key, bool defaultVal = false) const {
            auto it = attributes.find(key);
            if (it != attributes.end()) {
                std::string s = it->second;
                for (auto& c : s) c = static_cast<char>(tolower(c));
                return (s == "true" || s == "1" || s == "yes");
            }
            return defaultVal;
        }
    };

    static bool parseXmlTree(const std::string& xml, XmlElement& root);
    static Frame parseFrame(const XmlElement& elem);
    static void populateActor(const XmlElement& root, AnimatedActor& outActor);
};

} // namespace Anm2
