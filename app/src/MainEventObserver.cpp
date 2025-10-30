#include "MainEventObserver.hpp"

#include <MainController.hpp>

namespace app {

void Observer::on_window_resize(int width, int height) {
    auto main_controller = engine::core::Controller::get<MainController>();
    main_controller->window_resize(width, height);
}

}// namespace app
