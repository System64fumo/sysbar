#include "module.hpp"

#include <gtkmm/gestureclick.h>
#include <glibmm/dispatcher.h>

module::module(sysbar* window, const bool& icon_on_start) : win(window), icon_on_start(icon_on_start) {
	// TODO: Read config to see if the icon should appear before or after
	// the label.

	// TODO: Read config to see if the label should be displayed for the module.

	// Initialization
	add_css_class("module");
	append(label_info);
	set_cursor(Gdk::Cursor::create("pointer"));

	// Set orientation
	if (win->position % 2) {
		Gtk::Orientation orientation = Gtk::Orientation::VERTICAL;
		set_orientation(orientation);
	}

	if (icon_on_start) {
		prepend(image_icon);
		if (win->position % 2)
			label_info.set_margin_bottom(win->size / 3);
		else
			label_info.set_margin_end(win->size / 3);
	}
	else {
		append(image_icon);
		if (win->position % 2)
			label_info.set_margin_top(win->size / 3);
		else
			label_info.set_margin_start(win->size / 3);
	}

	// TODO: add user customizable margins
	image_icon.set_size_request(win->size, win->size);
	image_icon.set_pixel_size(window->icon_size);
}

void module::apply_show_config(const std::string& module_name, const bool& icon_default, const bool& label_default) {
	const std::string icon_cfg = win->config_main[module_name]["show-icon"];
	const std::string label_cfg = win->config_main[module_name]["show-label"];

	const bool show_icon = (icon_cfg == "true") || (icon_cfg.empty() && icon_default);
	const bool show_label = (label_cfg == "true") || (label_cfg.empty() && label_default);

	image_icon.set_visible(show_icon);
	label_info.set_visible(show_label);

	if (!show_icon && show_label) {
		if (icon_on_start)
			label_info.set_margin_end(0);
		else
			label_info.set_margin_start(0);
	}
}
