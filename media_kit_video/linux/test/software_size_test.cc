// This file is a part of media_kit
// (https://github.com/media-kit/media-kit).
//
// Copyright © 2021 & onwards, Hitesh Kumar Saini <saini123hitesh@gmail.com>.
// All rights reserved.
// Use of this source code is governed by MIT license that can be found in the
// LICENSE file.

#include "../include/media_kit_video/software_size.h"

namespace {

constexpr bool fits(std::int64_t width, std::int64_t height,
                    std::int64_t expected_width, std::int64_t expected_height) {
  const auto size = media_kit::fit_software_size(width, height);
  return size.width == expected_width && size.height == expected_height;
}

static_assert(fits(720, 1280, 608, 1080));
static_assert(fits(1080, 1920, 608, 1080));
static_assert(fits(2160, 3840, 608, 1080));
static_assert(fits(2560, 1080, 1920, 810));
static_assert(fits(2560, 1440, 1920, 1080));
static_assert(fits(3840, 2160, 1920, 1080));
static_assert(fits(2048, 2048, 1080, 1080));
static_assert(fits(1920, 1080, 1920, 1080));
static_assert(fits(1280, 720, 1280, 720));
static_assert(fits(320, 240, 320, 240));
static_assert(fits(1921, 1080, 1920, 1079));
static_assert(fits(1920, 1081, 1918, 1080));
static_assert(fits(0, 0, 0, 0));
static_assert(fits(720, 0, 0, 0));
static_assert(fits(0, 1280, 0, 0));
static_assert(fits(-1, 1280, 0, 0));
static_assert(fits(720, -1, 0, 0));
static_assert(fits(1, 100000, 1, 1080));
static_assert(fits(INT64_MAX, 1, 1920, 1));
static_assert(fits(INT64_MAX, INT64_MAX, 1080, 1080));

}  // namespace
