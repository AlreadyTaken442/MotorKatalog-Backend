#include <drogon/drogon.h>

int main() {
    drogon::app()
        .loadConfigFile("config.json")  // DB-Credentials, Port etc.
        .run();
}