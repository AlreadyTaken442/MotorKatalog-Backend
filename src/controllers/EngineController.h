#pragma once
#include <drogon/HttpController.h>

class EngineController : public drogon::HttpController<EngineController> {
public:
    METHOD_LIST_BEGIN
        ADD_METHOD_TO(EngineController::getAll,     "/api/engines",           Get);
        ADD_METHOD_TO(EngineController::getById,    "/api/engines/{id}",      Get);
        ADD_METHOD_TO(EngineController::getByGen,   "/api/engines?generation={gen}", Get);
    METHOD_LIST_END

    void getAll   (const HttpRequestPtr&, std::function<void(const HttpResponsePtr&)>&&);
    void getById  (const HttpRequestPtr&, std::function<void(const HttpResponsePtr&)>&&, std::string id);
    void getByGen (const HttpRequestPtr&, std::function<void(const HttpResponsePtr&)>&&);
};