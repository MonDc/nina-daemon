#include <httplib.h>
#include <nlohmann/json.hpp>

int main() {
    httplib::Server svr;

    svr.Get("/ping", [](const httplib::Request&, httplib::Response& res) {
        nlohmann::json j = {{"ok", true}};
        res.set_content(j.dump(), "application/json");
    });

    svr.listen("0.0.0.0", 8080);
    return 0;
}