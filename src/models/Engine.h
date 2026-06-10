#include <string>
#include <json/json.h>

struct Engine {
    std::string id;
    std::string code;
    std::string generation;
    // ...
    Json::Value toJson() const;
};