#include "HttpServer.hpp"

namespace audioled::net {
    void HttpServer::Start(std::string_view host, std::uint16_t port, std::string_view staticFilesPath) {
        thread = std::thread([this, host, port, staticFilesPath] {
            Listen(host, port, staticFilesPath);
        });
    }

    void HttpServer::RegisterMethod(HttpMethod method, std::string_view path, RequestHandler handler) {
        switch (method) {
            case HttpMethod::Get: {
                server.Get(path.data(), [h = std::move(handler)](const auto& req, auto& res) {
                    RegisterMethodHelper(h, req, res);
                });
                break;
            }
            case HttpMethod::Post: {
                server.Post(path.data(), [h = std::move(handler)](const auto& req, auto& res) {
                    RegisterMethodHelper(h, req, res);
                });
                break;
            }
            case HttpMethod::Put: {
                server.Put(path.data(), [h = std::move(handler)](const auto& req, auto& res) {
                    RegisterMethodHelper(h, req, res);
                });
                break;
            }
            case HttpMethod::Delete: {
                server.Delete(path.data(), [h = std::move(handler)](const auto& req, auto& res) {
                    RegisterMethodHelper(h, req, res);
                });
                break;
            }
            default: break;
        }
    }

    void HttpServer::RegisterMethodHelper(const RequestHandler &handler, const httplib::Request &req,
        httplib::Response &res) {
        HttpResponse response = handler({req.body});
        res.set_content(response.body, response.contentType);
        res.status = response.status;
    }

    void HttpServer::Listen(std::string_view host, std::uint16_t port, std::string_view staticFilesPath) {
        server.set_mount_point("/", staticFilesPath.data());
        std::cout << "Listening on " << host << ":" << port << "\n";
        server.listen(host.data(), port);
    }
}
