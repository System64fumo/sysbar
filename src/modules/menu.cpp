#include "menu.hpp"
#include "../config_parser.hpp"
#include <glibmm/spawn.h>

module_menu::module_menu(sysbar* window, const bool& icon_on_start) : module(window, icon_on_start) {
	add_css_class("module_menu");

	// TODO: Add option to set other icons maybe even images?
	apply_show_config("menu", true, false);
	if (image_icon.get_visible())
		image_icon.set_from_icon_name(win->config_main["menu"]["icon-name"]);

	if (label_info.get_visible())
		label_info.set_text(win->config_main["menu"]["label-text"]);

	// Custom on_clicked handle
	gesture_click = Gtk::GestureClick::create();
	gesture_click->set_button(GDK_BUTTON_PRIMARY);
	gesture_click->signal_pressed().connect(sigc::mem_fun(*this, &module_menu::on_clicked));
	add_controller(gesture_click);
}

void module_menu::on_clicked(const int& n_press, const double& x, const double& y) {
	// TODO: Add native sysmenu integration if no command is specified
	// TODO: Add custom command support

	try {
		Glib::spawn_command_line_async("pkill -34 sysmenu || pkill -34 sysshell");
	} catch (const Glib::Error& e) {
		std::fprintf(stderr, "Failed to signal app launcher: %s\n", e.what());
	}

	// Prevent gestures bellow from triggering
	gesture_click->reset();
}
