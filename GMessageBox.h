#pragma once

#include <vector>
#include <functional>
#include <algorithm>
#include <utility>
#include <memory>
#include <cassert>

#include <gtkmm.h>
#include <gdk/gdkkeysyms.h>


struct GMessageBox
{
	enum class Icon
	{
		None,   // do not display the icon.
		Information, Warning, Error, Question
	};

	enum class Button
	{
		Ok, Cancel, Yes, No, Retry, TryAgain, Ignore, Abort, Continue
	};

	template <Button... Btns>
	struct Buttons : std::vector<Button>
	{	static_assert(sizeof...(Btns) > 0, "Buttons must have at least one template argument");
		Buttons() : std::vector<Button>({Btns...}) {}
	};

	struct Buttons_Ok : Buttons<Button::Ok> {};
	struct Buttons_Ok_Cancel : Buttons<Button::Ok, Button::Cancel> {};
	struct Buttons_Retry_Cancel : Buttons<Button::Retry, Button::Cancel> {};
	struct Buttons_Yes_No : Buttons<Button::Yes, Button::No> {};
	struct Buttons_Yes_No_Cancel : Buttons<Button::Yes, Button::No, Button::Cancel> {};
	struct Buttons_Abort_Retry_Ignore : Buttons<Button::Abort, Button::Retry, Button::Ignore> {};
	struct Buttons_Cancel_TryAgain_Continue : Buttons<Button::Cancel, Button::TryAgain, Button::Continue> {};

public:
	GMessageBox() {}
	GMessageBox(Icon icon);
	GMessageBox(const std::vector<Button>& buttons);
	GMessageBox(std::vector<Button>&& buttons);
	GMessageBox(Icon icon, const std::vector<Button>& buttons);
	GMessageBox(Icon icon, std::vector<Button>&& buttons);

	GMessageBox& SetIcon(Icon icon) { m_Icon = icon; return *this; }
	Icon GetIcon() const { return m_Icon; }

	GMessageBox& SetButtons(const std::vector<Button>& buttons);
	GMessageBox& SetButtons(std::vector<Button>&& buttons);
	const std::vector<Button>& GetButtons() const { return m_Buttons; }

	GMessageBox& SetButtonText(Button btn, const Glib::ustring& buttonText);
	const Glib::ustring& GetButtonText(Button btn) const { return m_ButtonText[(int)btn]; }

	GMessageBox& SetIconSize(int size) { m_iIconSize = size; return *this; }
	GMessageBox& SetPadding(int padding) { m_iPadding = padding; return *this; }
	GMessageBox& SetRowsGap(int gap) { m_iRowsGap = gap; return *this; }
	GMessageBox& SetIconTextGap(int gap) { m_iIconTextGap = gap; return *this; }
	GMessageBox& SetMaxWidthChars(int chars) { m_iMaxWidthChars = chars; return *this; }
	GMessageBox& SetButtonWidth(int width) { m_iMinButtonWidth = width; return *this; }
	void GetParams(
			int* iconSize/*or null*/,   // icon size in pixels.
			int* padding/*or null*/,   // window inner padding in pixels.
			int* rowsGap/*or null*/,   // gap between Icon-Text row and Buttons row in pixels.
			int* iconTextGap/*or null*/,   // gap between Icon and Text in pixels.
			int* maxWidthChars/*or null*/,   // maximum number of characters per line of message text.
			int* minButtonWidth/*or null*/   // minimum button width in pixels.
		) const;

	Button ShowSync(Gtk::Window* parent/*or null*/, const Glib::ustring& title, const Glib::ustring& message);
	void ShowAsync(Gtk::Window* parent/*or null*/, const Glib::ustring& title, const Glib::ustring& message,
		const std::function<void(Button)>& onButtonClick = nullptr);

private:
	Icon m_Icon = Icon::Information;
	int m_iIconSize = 32;   // icon size in pixels.

	std::vector<Button> m_Buttons = {Button::Ok};
	Glib::ustring m_ButtonText[9] = {   // text for each button.
		"OK", "Cancel", "Yes", "No", "Retry", "Try Again", "Ignore", "Abort", "Continue"};

	int m_iPadding = 14;   // window inner padding in pixels.
	int m_iRowsGap = 14;   // gap between the Icon-Text row and the Buttons row in pixels.
	int m_iIconTextGap = 12;   // gap between Icon and Text in pixels.
	int m_iMaxWidthChars = 80;   // maximum number of characters per line of message text.
	int m_iMinButtonWidth = 80;   // minimum button width in pixels.

	std::unique_ptr<Gtk::Window> BuildLayout(Gtk::Window* parent/*or null*/, const Glib::ustring& title,
		const Glib::ustring& message, const std::function<void(Gtk::Window*,Button)>& onButtonClick);
	const char* GetIconName() const;
	// true if closing the window by clicking the corner close button, via the context menu, or with Alt+F4 is allowed.
	bool IsCloseEnable() const;
};

struct GMessageBoxWarning : GMessageBox
{
	GMessageBoxWarning() : GMessageBox(Icon::Warning) {}
	GMessageBoxWarning(const std::vector<Button>& buttons) : GMessageBox(Icon::Warning, buttons) {}
	GMessageBoxWarning(std::vector<Button>&& buttons) : GMessageBox(Icon::Warning, std::move(buttons)) {}
};

struct GMessageBoxError : GMessageBox
{
	GMessageBoxError() : GMessageBox(Icon::Error) {}
	GMessageBoxError(const std::vector<Button>& buttons) : GMessageBox(Icon::Error, buttons) {}
	GMessageBoxError(std::vector<Button>&& buttons) : GMessageBox(Icon::Error, std::move(buttons)) {}
};
struct GMessageBoxQuestion : GMessageBox
{
	GMessageBoxQuestion() : GMessageBox(Icon::Question) {}
	GMessageBoxQuestion(const std::vector<Button>& buttons) : GMessageBox(Icon::Question, buttons) {}
	GMessageBoxQuestion(std::vector<Button>&& buttons) : GMessageBox(Icon::Question, std::move(buttons)) {}
};



inline GMessageBox::GMessageBox(Icon icon) :
	m_Icon(icon) {}

inline GMessageBox::GMessageBox(const std::vector<Button>& buttons) :
	m_Buttons(buttons)
{
	assert(!m_Buttons.empty());
}
inline GMessageBox::GMessageBox(std::vector<Button>&& buttons) :
	m_Buttons( std::move(buttons) )
{
	assert(!m_Buttons.empty());
}

inline GMessageBox::GMessageBox(Icon icon, const std::vector<Button>& buttons) :
	m_Icon(icon), m_Buttons(buttons)
{
	assert(!m_Buttons.empty());
}
inline GMessageBox::GMessageBox(Icon icon, std::vector<Button>&& buttons) :
	m_Icon(icon), m_Buttons( std::move(buttons) )
{
	assert(!m_Buttons.empty());
}


inline GMessageBox& GMessageBox::SetButtons(const std::vector<Button>& buttons)
{
	assert(!buttons.empty());
	m_Buttons = buttons;
	return *this;
}
inline GMessageBox& GMessageBox::SetButtons(std::vector<Button>&& buttons)
{
	assert(!buttons.empty());
	m_Buttons = std::move(buttons);
	return *this;
}


inline GMessageBox& GMessageBox::SetButtonText(Button btn, const Glib::ustring& buttonText)
{
	m_ButtonText[(int)btn] = buttonText;
	return *this;
}


inline void GMessageBox::GetParams(int* iconSize/*or null*/, int* padding/*or null*/,
	int* rowsGap/*or null*/, int* iconTextGap/*or null*/,
	int* maxWidthChars/*or null*/, int* minButtonWidth/*or null*/) const
{
	if(iconSize)
		*iconSize = m_iIconSize;
	if(padding)
		*padding = m_iPadding;
	if(rowsGap)
		*rowsGap = m_iRowsGap;
	if(iconTextGap)
		*iconTextGap = m_iIconTextGap;
	if(maxWidthChars)
		*maxWidthChars = m_iMaxWidthChars;
	if(minButtonWidth)
		*minButtonWidth = m_iMinButtonWidth;
}


inline auto GMessageBox::ShowSync(Gtk::Window* parent/*or null*/,
	const Glib::ustring& title, const Glib::ustring& message) -> Button
{
	auto loop = Glib::MainLoop::create();

	Button result = (m_Buttons.size() == 1 ? m_Buttons.front() : Button::Cancel);

	std::unique_ptr<Gtk::Window> form = BuildLayout(parent, title, message, [&](Gtk::Window* /*form*/, Button btn){
			result = btn;
			loop->quit();
		});

	const bool closeEnable = IsCloseEnable();
	form->signal_close_request().connect( [&](){
			if(!closeEnable)
				return true;
			loop->quit();
			return false;
		}, false);

	if(closeEnable)
	{
		auto controller = Gtk::EventControllerKey::create();
		form->add_controller(controller);
		controller->signal_key_pressed().connect( [&](guint keyval, guint /*keycode*/, Gdk::ModifierType /*state*/){
				if(keyval != GDK_KEY_Escape)
					return false;   // let the event propagate further
				form->close();
				return true;
			}, false);
	}

	form->present();

	loop->run();

	return result;
}


inline void GMessageBox::ShowAsync(Gtk::Window* parent/*or null*/,
	const Glib::ustring& title, const Glib::ustring& message,
	const std::function<void(Button)>& onButtonClick/*or nullptr*/)
{
	Gtk::Window* form = BuildLayout(parent, title, message, [onButtonClick](Gtk::Window* form, Button btn){
			if(onButtonClick)
				onButtonClick(btn);
			form->set_visible(false);
		}).release();

	const bool closeEnable = IsCloseEnable();

	const Button closeResult = (m_Buttons.size() == 1 ? m_Buttons.front() : Button::Cancel);
	form->signal_close_request().connect( [closeEnable,onButtonClick,closeResult](){
			if(!closeEnable)
				return true;
			if(onButtonClick)
				onButtonClick(closeResult);
			return false;
		}, false);

	if(closeEnable)
	{
		auto controller = Gtk::EventControllerKey::create();
		form->add_controller(controller);
		controller->signal_key_pressed().connect( [form](guint keyval, guint /*keycode*/, Gdk::ModifierType /*state*/){
				if(keyval != GDK_KEY_Escape)
					return false;   // let the event propagate further
				form->close();
				return true;
			}, false);
	}

	// Deferred window deletion.
	form->set_hide_on_close(true);
	form->signal_hide().connect([form](){
			Glib::signal_idle().connect_once([form](){
				delete form;
			});
		});

	form->present();
}


inline std::unique_ptr<Gtk::Window> GMessageBox::BuildLayout(Gtk::Window* parent/*or null*/,
	const Glib::ustring& title, const Glib::ustring& message,
	const std::function<void(Gtk::Window*,Button)>& onButtonClick)
{
	std::unique_ptr<Gtk::Window> form = std::make_unique<Gtk::Window>();
	if(parent)
		form->set_transient_for(*parent);
	form->set_modal(true);
	form->set_resizable(false);
	form->set_title(title);
	form->set_deletable( IsCloseEnable() );   // show or hide the close button in the corner of the window.

	// Outer vertical container.
	auto* vbox = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::VERTICAL, m_iRowsGap);
	vbox->set_margin(m_iPadding);   // inner padding of the window on all sides.

		// Top row: icon on the left, message on the right.
		auto* topRow = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::HORIZONTAL, m_iIconTextGap);

			if(m_Icon != Icon::None)
			{
				auto* icon = Gtk::make_managed<Gtk::Image>();
				icon->set_from_icon_name( GetIconName() );
				icon->set_pixel_size(m_iIconSize);
				icon->set_valign(Gtk::Align::CENTER);
				topRow->append(*icon);
			}

			auto* msg = Gtk::make_managed<Gtk::Label>(message);
			// Make the Gtk::Label itself expand to the full width of the right part of the row.
			msg->set_hexpand(true);
			msg->set_halign(Gtk::Align::FILL);
			msg->set_xalign(0.0f);
			// Enable line wrapping when the limit is reached.
			msg->set_wrap(true);
			msg->set_wrap_mode(Pango::WrapMode::WORD_CHAR);
			// Make the window grow to the width of the text up to m_iMaxWidthChars.
			msg->set_natural_wrap_mode(Gtk::NaturalWrapMode::NONE);
			msg->set_max_width_chars(m_iMaxWidthChars);
			topRow->append(*msg);

		vbox->append(*topRow);

		// Bottom row with buttons.
		auto* bottomRow = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::HORIZONTAL, 20);
		bottomRow->set_halign(Gtk::Align::CENTER);
		bottomRow->set_homogeneous(true);

			for(const Button btn : m_Buttons)
			{
				auto* button = Gtk::make_managed<Gtk::Button>( m_ButtonText[(int)btn] );
				button->set_size_request(m_iMinButtonWidth, -1);
				button->signal_clicked().connect( sigc::bind(onButtonClick,form.get(),btn) );
				bottomRow->append(*button);
			}

		vbox->append(*bottomRow);

	form->set_child(*vbox);

	return form;
}


inline const char* GMessageBox::GetIconName() const
{
	if(m_Icon == Icon::Information)
		return "dialog-information";
	if(m_Icon == Icon::Warning)
		return "dialog-warning";
	if(m_Icon == Icon::Error)
		return "dialog-error";
	assert(m_Icon == Icon::Question);
	return "dialog-question";
}

inline bool GMessageBox::IsCloseEnable() const
{
	return m_Buttons.empty() ||   // if no buttons are provided, closing the window is permitted.
		m_Buttons.size() == 1 || 
		std::any_of(m_Buttons.cbegin(),m_Buttons.cend(), [](const Button& btn){ return btn == Button::Cancel; });
}


