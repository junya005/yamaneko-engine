#pragma once

#include "GameApp.h"
#include "yamaneko/core/main/EntryPoint.h"

Application* yamaneko_engine::CreateApplication() {
    return new GameApp();
}
