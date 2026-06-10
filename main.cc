#include <drogon/drogon.h>

int main() {
    // Lädt die Konfiguration (Pfad anpassen, falls die Datei woanders liegt)
    drogon::app().loadConfigFile("../config.json");
    
    // Startet das Framework (Port 8080 aus der JSON wird nun verwendet)
    drogon::app().run();
    return 0;
}
