#pragma once
#include <string_view>
#include <vector>
#include <curl/curl.h>

namespace audioled::net {
    class HttpClient {
    public:
        HttpClient();
        ~HttpClient();
        std::vector<std::byte> Get(std::string_view url);
    private:
        CURL* curl{};
        static size_t OnGet(void* data, size_t size, size_t n, void* output);
    };
}