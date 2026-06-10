#pragma once
#include <drogon/drogon.h>
#include <drogon/HttpController.h>

class MotorController : public drogon::HttpController<MotorController> {
public:
    METHOD_LIST_BEGIN
        ADD_METHOD_TO(MotorController::getMotors, "/motors", drogon::Get);
    METHOD_LIST_END

    void getMotors(const drogon::HttpRequestPtr& req,
                   std::function<void(const drogon::HttpResponsePtr&)>&& callback);
};