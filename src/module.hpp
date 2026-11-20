#pragma once
#include "config.hpp"
#include "window.hpp"

#include <string>
#include <gtkmm/label.h>
#include <gtkmm/image.h>

class module : public Gtk::Box {
	public:
		module(sysbar*, const bool& = true);
		Gtk::Label label_info;
		Gtk::Image image_icon;
		sysbar* win;
		void apply_show_config(const std::string& module_name, const bool& icon_default = true, const bool& label_default = true);

	private:
		bool icon_on_start;
		void on_dispatcher();
};
