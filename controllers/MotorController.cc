#include "MotorController.h"
#include <drogon/drogon.h>

void MotorController::getMotors(const drogon::HttpRequestPtr& req,
                                std::function<void(const drogon::HttpResponsePtr&)>&& callback)
{
    auto dbClient = drogon::app().getDbClient("default");

    dbClient->execSqlAsync(
        "SELECT enginecode, displayname, firstbuildyear, lastbuildyear, "
        "displacement_ccm, cylinders, cylinderarrangement, valves, "
        "bore_mm, stroke_mm, compression, power_kw, horsepower, "
        "powerat_rpm, torque_nm, torqueat_rpm, revlimit_rpm, "
        "fueltype, injectionsystem, aspiration, "
        "engineweight_kg, oilcapacity_l, emissionstandard "
        "FROM engine;",
        // callback direkt per move in das erste Lambda übergeben
                // callback direkt per move in das erste Lambda übergeben
        [callback = std::move(callback)](const drogon::orm::Result& result) {
            // KEIN jsonRet mehr nutzen, sondern direkt das Array deklarieren
            Json::Value data(Json::arrayValue);

            for (const auto& row : result) {
                Json::Value motor;
                motor["enginecode"]          = row["enginecode"].as<std::string>();
                motor["displayname"]         = row["displayname"].as<std::string>();

                motor["firstbuildyear"]      = row["firstbuildyear"].isNull()   ? Json::Value() : row["firstbuildyear"].as<int>();
                motor["lastbuildyear"]       = row["lastbuildyear"].isNull()    ? Json::Value() : row["lastbuildyear"].as<int>();
                motor["displacement_ccm"]    = row["displacement_ccm"].isNull() ? Json::Value() : row["displacement_ccm"].as<int>();
                motor["cylinders"]           = row["cylinders"].isNull()        ? Json::Value() : row["cylinders"].as<int>();
                motor["cylinderarrangement"] = row["cylinderarrangement"].isNull() ? Json::Value() : row["cylinderarrangement"].as<std::string>();
                motor["valves"]              = row["valves"].isNull()           ? Json::Value() : row["valves"].as<int>();
                motor["bore_mm"]             = row["bore_mm"].isNull()          ? Json::Value() : row["bore_mm"].as<double>();
                motor["stroke_mm"]           = row["stroke_mm"].isNull()        ? Json::Value() : row["stroke_mm"].as<double>();
                motor["compression"]         = row["compression"].isNull()      ? Json::Value() : row["compression"].as<double>();
                motor["power_kw"]            = row["power_kw"].isNull()         ? Json::Value() : row["power_kw"].as<int>();
                motor["horsepower"]          = row["horsepower"].isNull()       ? Json::Value() : row["horsepower"].as<int>();
                motor["powerat_rpm"]         = row["powerat_rpm"].isNull()      ? Json::Value() : row["powerat_rpm"].as<int>();
                motor["torque_nm"]           = row["torque_nm"].isNull()        ? Json::Value() : row["torque_nm"].as<int>();
                motor["torqueat_rpm"]        = row["torqueat_rpm"].isNull()     ? Json::Value() : row["torqueat_rpm"].as<int>();
                motor["revlimit_rpm"]        = row["revlimit_rpm"].isNull()     ? Json::Value() : row["revlimit_rpm"].as<int>();
                motor["fueltype"]            = row["fueltype"].isNull()         ? Json::Value() : row["fueltype"].as<std::string>();
                motor["injectionsystem"]     = row["injectionsystem"].isNull()  ? Json::Value() : row["injectionsystem"].as<std::string>();
                motor["aspiration"]          = row["aspiration"].isNull()       ? Json::Value() : row["aspiration"].as<std::string>();
                motor["engineweight_kg"]     = row["engineweight_kg"].isNull()  ? Json::Value() : row["engineweight_kg"].as<int>();
                motor["oilcapacity_l"]       = row["oilcapacity_l"].isNull()    ? Json::Value() : row["oilcapacity_l"].as<double>();
                motor["emissionstandard"]    = row["emissionstandard"].isNull() ? Json::Value() : row["emissionstandard"].as<std::string>();

                data.append(motor);
            }

            // Sende das Array direkt als Antwort an Angular
            auto resp = drogon::HttpResponse::newHttpJsonResponse(data);
            callback(resp); 
        },

        // Für den Fehlerfall erstellen wir einfach eine Kopie des Callbacks vor dem Move
        [callback](const drogon::orm::DrogonDbException& e) {
            Json::Value jsonRet;
            jsonRet["status"]  = "error";
            jsonRet["message"] = e.base().what();
            auto resp = drogon::HttpResponse::newHttpJsonResponse(jsonRet);
            resp->setStatusCode(drogon::k500InternalServerError);
            callback(resp);
        }
    );
}

void MotorController::getAllEngines(const drogon::HttpRequestPtr& req,
                                   std::function<void(const drogon::HttpResponsePtr&)>&& callback)
{
    auto dbClient = drogon::app().getDbClient("default");

dbClient->execSqlAsync(
    "SELECT enginecode, displayname, firstbuildyear, lastbuildyear, "
    "horsepower, torque_nm, displacement_ccm, cylinders, "
    "fueltype, aspiration FROM engine;",
    [callback = std::move(callback)](const drogon::orm::Result& result) {
            Json::Value data(Json::arrayValue);

            for (const auto& row : result) {
                Json::Value motor;
                motor["enginecode"]  = row["enginecode"].as<std::string>();
                motor["displayname"] = row["displayname"].as<std::string>();
                motor["firstbuildyear"] = row["firstbuildyear"].isNull() ? Json::Value() : row["firstbuildyear"].as<int>();
                motor["lastbuildyear"]  = row["lastbuildyear"].isNull()  ? Json::Value() : row["lastbuildyear"].as<int>();
                motor["horsepower"]      = row["horsepower"].isNull()      ? Json::Value() : row["horsepower"].as<int>();
                motor["torque_nm"]      = row["torque_nm"].isNull()      ? Json::Value() : row["torque_nm"].as<int>();
                motor["displacement_ccm"] = row["displacement_ccm"].isNull() ? Json::Value() : row["displacement_ccm"].as<int>();
                motor["cylinders"]       = row["cylinders"].isNull()       ? Json::Value() : row["cylinders"].as<int>();
                motor["fueltype"]       = row["fueltype"].isNull()       ? Json::Value() : row["fueltype"].as<std::string>();
                motor["aspiration"]      = row["aspiration"].isNull()      ? Json::Value() : row["aspiration"].as<std::string>();
                data.append(motor);
            }

            auto resp = drogon::HttpResponse::newHttpJsonResponse(data);
            callback(resp); 
        },
        [callback](const drogon::orm::DrogonDbException& e) {
            Json::Value jsonRet;
            jsonRet["status"]  = "error";
            jsonRet["message"] = e.base().what();
            auto resp = drogon::HttpResponse::newHttpJsonResponse(jsonRet);
            resp->setStatusCode(drogon::k500InternalServerError);
            callback(resp);
        }
    );
}