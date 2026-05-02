#include <drogon/drogon.h>

int main() {
    drogon::app()
        .registerHandler("/health",
            [](const drogon::HttpRequestPtr&,
               std::function<void(const drogon::HttpResponsePtr&)>&& callback) {
                auto resp = drogon::HttpResponse::newHttpResponse();
                resp->setBody("{\"status\":\"ok\"}");
                resp->setContentTypeCode(drogon::CT_APPLICATION_JSON);
                callback(resp);
            },
            {drogon::Get});

    drogon::app().addListener("0.0.0.0", 8080).run();
    return 0;
}
