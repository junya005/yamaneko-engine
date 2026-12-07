// Copyright 2026 Junya005
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

/// @file RHIDeviceDesc.h
/// デバイス記述に関する構造体の定義。

#pragma once

namespace yamaneko_engine::director
{
    struct RHIDeviceDesc {
        int api_version_major = 3;
        int api_version_minor = 2;
        bool enable_debug_layer = false;
        bool enable_vsync = true;
    };
}