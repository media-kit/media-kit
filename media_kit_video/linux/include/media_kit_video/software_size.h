// This file is a part of media_kit
// (https://github.com/media-kit/media-kit).
//
// Copyright © 2021 & onwards, Hitesh Kumar Saini <saini123hitesh@gmail.com>.
// All rights reserved.
// Use of this source code is governed by MIT license that can be found in the
// LICENSE file.

#ifndef MEDIA_KIT_VIDEO_SOFTWARE_SIZE_H_
#define MEDIA_KIT_VIDEO_SOFTWARE_SIZE_H_

#include <algorithm>
#include <cstdint>

// Limit the frame size to 1080p in software rendering.
// This is for performance reasons & to avoid allocating too much memory.
#define SW_RENDERING_MAX_WIDTH 1920
#define SW_RENDERING_MAX_HEIGHT 1080

namespace media_kit {

struct SoftwareSize {
  std::int64_t width;
  std::int64_t height;
};

constexpr SoftwareSize fit_software_size(std::int64_t width,
                                         std::int64_t height) {
  if (width <= 0 || height <= 0) {
    return {0, 0};
  }
  if (width <= SW_RENDERING_MAX_WIDTH && height <= SW_RENDERING_MAX_HEIGHT) {
    return {width, height};
  }

  const double scale =
      std::min(static_cast<double>(SW_RENDERING_MAX_WIDTH) / width,
               static_cast<double>(SW_RENDERING_MAX_HEIGHT) / height);
  const auto scaled = [scale](std::int64_t value) {
    return std::max<std::int64_t>(
        1, static_cast<std::int64_t>(value * scale + 0.5));
  };
  return {scaled(width), scaled(height)};
}

}  // namespace media_kit

#endif  // MEDIA_KIT_VIDEO_SOFTWARE_SIZE_H_
