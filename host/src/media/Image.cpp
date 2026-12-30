#include "Image.hpp"
#include "../stb_image.h"

namespace audioled::media {

    Image::Image(const std::vector<std::byte> &data) {
        imageData = stbi_load_from_memory(reinterpret_cast<stbi_uc const*>(data.data()), data.size(), &width, &height, nullptr, 3);
    }

    Image::~Image() {
        stbi_image_free(imageData);
    }

    Image Image::FromBytes(const std::vector<std::byte> &data) {
        return Image{data};
    }

    std::uint32_t Image::Width() const {
        return width;
    }

    std::uint32_t Image::Height() const {
        return height;
    }

    const std::uint8_t * Image::Data() const {
        return imageData;
    }
}