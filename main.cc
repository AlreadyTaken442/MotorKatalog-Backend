#include <drogon/drogon.h>

int main() {
    // Lädt die Konfiguration (Pfad anpassen, falls die Datei woanders liegt)
    drogon::app().loadConfigFile("../config.json");
    
    // 1. OPTIONS-Preflight-Anfragen abfangen und beantworten
    drogon::app().registerPreRoutingAdvice([](const drogon::HttpRequestPtr &req,
                                              drogon::FilterCallback &&stop,
                                              drogon::FilterChainCallback &&pass) {
        if (req->method() == drogon::Options) {
            auto resp = drogon::HttpResponse::newHttpResponse();
            resp->addHeader("Access-Control-Allow-Origin", "*");
            resp->addHeader("Access-Control-Allow-Methods", "GET, POST, PUT, DELETE, OPTIONS");
            resp->addHeader("Access-Control-Allow-Headers", "*");
            stop(resp); // Stoppt das Routing und sendet die Antwort sofort
        } else {
            pass(); // Normal weiterleiten für GET, POST etc.
        }
    });

    // 2. CORS-Header an alle regulären API-Antworten anhängen
    drogon::app().registerPostHandlingAdvice([](const drogon::HttpRequestPtr &req, 
                                                const drogon::HttpResponsePtr &resp) {
        resp->addHeader("Access-Control-Allow-Origin", "*");
    });

    // Startet das Framework (Port 8080 aus der JSON wird nun verwendet)
    drogon::app().run();
    return 0;
}
