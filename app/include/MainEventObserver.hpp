#ifndef MATF_RG_PROJECT_MAINEVENTOBSERVER_HPP
#define MATF_RG_PROJECT_MAINEVENTOBSERVER_HPP

#include <engine/platform/PlatformEventObserver.hpp>

namespace app {

class Observer final : public engine::platform::PlatformEventObserver {

    void on_window_resize(int width, int height) override;

};

}

#endif//MATF_RG_PROJECT_MAINEVENTOBSERVER_HPP
