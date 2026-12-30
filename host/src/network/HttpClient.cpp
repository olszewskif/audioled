#include "HttpClient.hpp"

#include <iostream>
#include <span>

namespace audioled::net {

    HttpClient::HttpClient() {
        CURLcode res = curl_global_init(CURL_GLOBAL_DEFAULT);
        if (res != CURLE_OK) {
            throw std::runtime_error("Failed to initialize global CURL context!");
        }

        curl = curl_easy_init();
        if (!curl) {
            throw std::runtime_error("Failed to initialize CURL!");
        }
    }

    HttpClient::~HttpClient() {
        curl_easy_cleanup(curl);
        curl_global_cleanup();
    }

    std::vector<std::byte> HttpClient::Get(std::string_view url) {
        std::vector<std::byte> data{};

        curl_easy_setopt(curl, CURLOPT_URL, url.data());
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, OnGet);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &data);
        curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);

        CURLcode res = curl_easy_perform(curl);
        if (res != CURLE_OK) {
            std::cerr << "Failed to GET the data from " << url << "!\n";
            return {};
        }
        else std::cout << "Successfully fetched the data from " << url << "!\n";

        return data;
    }

    size_t HttpClient::OnGet(void *data, size_t size, size_t n, void *output) {
        auto* out = static_cast<std::vector<std::byte>*>(output);
        const auto* in = static_cast<const std::byte*>(data);
        out->insert(out->end(), in, in + size * n);
        return size * n;
    }
}
