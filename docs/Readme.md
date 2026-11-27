# Modal dialog window widget (GTKmm 4)

`GMessageBox` is designed for showing modal messages with an icon and a set of buttons. It allows obtaining the user's response as the pressed button either by blocking the thread (`ShowSync`) or without blocking it (`ShowAsync`).

The code complies with the **C++17** standard.

![Error dialog example](image1.png)

![Question dialog example](image2.png)

## Features

- 4 icon types: `Information`, `Warning`, `Error`, `Question`. Or the icon can be hidden (`None`).
- An arbitrary set of buttons from a fixed list (`Ok`, `Cancel`, `Yes`,
  `No`, `Retry`, `TryAgain`, `Ignore`, `Abort`, `Continue`).
- Ready-made button sets: `Buttons_Ok`, `Buttons_Ok_Cancel`,
  `Buttons_Retry_Cancel`, `Buttons_Yes_No`, `Buttons_Yes_No_Cancel`,
  `Buttons_Abort_Retry_Ignore`, `Buttons_Cancel_TryAgain_Continue`.
- Custom button set via an initializer list or the `Buttons<...>` template.
- Overriding the text of any button (localization).
- Appearance settings: icon size, padding, gaps,
  maximum text width in characters, minimum button width.
- Synchronous mode (`ShowSync`) — blocks the calling thread until a button is pressed
  or the window is closed, and returns the selected button.
- Asynchronous mode (`ShowAsync`) — does not block the thread; the result is passed to
  the callback.


## Usage Rules

### 1. Behavior when closing the window

The closing logic depends on the button composition:

| Situation                                  | Is closing allowed? | What is returned / passed to the callback |
|-------------------------------------------|---------------------|-------------------------------------------|
| One button                                | Yes                 | That single button                        |
| Multiple buttons, including `Cancel`      | Yes                 | `Cancel`                                  |
| Multiple buttons without `Cancel`         | No                  | —                                         |

When closing is allowed:
- the close button is shown in the corner of the window;
- `Esc` and `Alt+F4` work;
- when closing, `ShowSync` returns `Cancel` or the single button,
  and `ShowAsync` calls the callback with the same value.

When closing is prohibited, the close button is hidden (or not, depends on your OS), and `Esc` and `Alt+F4` are ignored.

### 2. Synchronous and asynchronous mode

`ShowSync` starts a nested `Glib::MainLoop` and returns control only
after the user responds.

`ShowAsync` returns control immediately. The window deletes itself after hiding.

### 3. Window

The window is created as modal and can be attached to a parent. The window does not resize. Its width adjusts to the message text taking `SetMaxWidthChars` into account, after which line wrapping is enabled.

### 4. Icons

Icons are taken from the theme. The standard theme names are used: `dialog-information`, `dialog-warning`,
`dialog-error`, `dialog-question`.

## Usage Examples

### Simplest synchronous dialog

```cpp
GMessageBox box;   // default: Information icon and OK button
const GMessageBox::Button pressed =
    box.ShowSync(parent/*or nullptr*/, "Title", "Message text");

if (pressed == GMessageBox::Button::Ok)
{
}
```

### Asynchronous dialog

```cpp
GMessageBox box(GMessageBox::Icon::Question, GMessageBox::Buttons_Yes_No_Cancel{});

box.ShowAsync(parent, "Confirmation", "Save changes?",
    [](GMessageBox::Button btn)
    {
        switch (btn)
        {
            case GMessageBox::Button::Yes:
                break;

            case GMessageBox::Button::No:
                break;

            case GMessageBox::Button::Cancel:
            default:
                // cancellation (including when closing the window)
                break;
        }
    });
// control is returned immediately, while the window continues to operate independently
```

### Custom button set

```cpp
GMessageBox box(GMessageBox::Icon::Error);
box.SetButtons({GMessageBox::Button::Abort,
    GMessageBox::Button::Retry, GMessageBox::Button::Ignore});
// this is equivalent to:
//   box.SetButtons(GMessageBox::Buttons_Abort_Retry_Ignore{});

GMessageBox::Button pressed =
    box.ShowSync(parent, "Error", "The operation could not be completed.");
```

### Using ready-made button sets

```cpp
// Available ready-made button sets:
//   Buttons_Ok
//   Buttons_Ok_Cancel
//   Buttons_Retry_Cancel
//   Buttons_Yes_No
//   Buttons_Yes_No_Cancel
//   Buttons_Abort_Retry_Ignore
//   Buttons_Cancel_TryAgain_Continue

GMessageBox box(GMessageBox::Icon::Question, GMessageBox::Buttons_Retry_Cancel{});
GMessageBox::Button btn = box.ShowSync(parent, "Net", "Try again?");
```

### Customizing appearance

```cpp
GMessageBox box(GMessageBox::Icon::Warning, {GMessageBox::Button::Ok});
box.SetPadding(20).SetRowsGap(16)
   .SetIconSize(48).SetIconTextGap(14)
   .SetMaxWidthChars(60)   // <--
   .SetButtonWidth(120);

box.ShowSync(parent, "Warning",
             "The very long message text that will wrap at word boundaries "
             "once a limit of 60 characters per line is reached.");
```

### Custom button labels (localization)

```cpp
GMessageBox box(GMessageBox::Icon::Information, GMessageBox::Buttons_Ok_Cancel{});
box.SetButtonText(GMessageBox::Button::Ok, "Akzeptieren");
box.SetButtonText(GMessageBox::Button::Cancel, "Abbrechen");

box.ShowSync(parent, "Bereit", "Einstellungen angewendet");
```

Good luck! :-)
