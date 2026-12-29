# Changelog

## Unreleased

- Theme enhancements add density spacing, forced-color overrides and child focus ring styles.
- CSS and keyframe helpers serialize nested styles, and theme style callbacks reuse the most recent result.
- Material themes support nested providers, color schemes, component defaults and responsive typography.
- Form and radio hooks expose control state. Labels focus their inputs, and autocomplete filters accented text.
- Material utility classes, icon factories, color tools and cancellable debounce are available from the Material entry point.
- `Menu` items take an `accessKey`, an underlined letter that runs the item.
- `autoFocus` works on `Button` and the other buttons, and a `Dialog` without it focuses itself, not a button.
- `Dialog`, `Modal` and `Drawer` tell `onClose` "backdropClick" for a press beside them, and `disableEscapeKeyDown` no longer blocks that press.
- The label of a pressed filled button is readable in the look of a Linux desktop.
- The look of a Linux desktop names its `color-scheme`, so its controls suit an app whose mode isn't the desktop's.
- On a Linux desktop the theme draws switches, sliders, progress bars and red buttons; buttons and fields use the desktop's text size and weight, and framed fields show the focus.
- `platform.css` is gone: each style file holds its own platform rules, and their order doesn't matter. Remove the import.
- An empty progress bar no longer looks full in the look of a Linux desktop.
- `createTheme` takes `typography.button.textTransform`; `"none"` keeps button labels as written.
- Buttons and links in the look of a Linux desktop keep the case of their label; Material pages show capitals.
- Every button variant has the same border and size; a focused field keeps its size. Paddings are 1px smaller to make room for the border.
- A carousel with new content shows its visible slide first; the hidden neighbors follow one frame later.
- Filled buttons keep their color on Linux: error is red instead of the accent. Dark themes use the same text colors as Material UI.
- Text on a color is white from a contrast of 3, as in Material UI; it was black on the teal accent.
- `systemTheme().due()` tells when `frame()` must run again, so an idle window can sleep.
- Import the theme CSS with `createTheme` and `spacing` from `ziran/mui/styles`.
- Accent-colored text and icons are readable in every desktop theme.
- `Snackbar` is a toast at the top right with an always visible × button; toasts stack.
- Pressed icon buttons keep their icon in light desktop themes.
- Add a carousel with swipes, keyboard and button navigation.
- Buttons accept `startIcon`, `endIcon` and `color="inherit"`.
- Tabs, menus, autocomplete and toggle buttons follow Material UI's keyboard behavior.
- Popovers, menus and snackbars report why they closed.
- Tables, breadcrumbs, avatars, chips, lists and form labels match Material UI more closely.
- Button and tab labels use Material UI's capitalization.
- Full-width form fields fit when focused.
- Inputs accept text limits, number limits and spell checking options.
- Poppers follow their anchor when it moves.
- ARIA, data and DOM attributes reach the underlying element.
- Actions keep their own click handler when their order changes.
- The license is BSD-3-Clause.
