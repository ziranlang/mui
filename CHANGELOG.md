# Changelog

## Unreleased

- Paint the selection background behind pressed buttons on Linux. The desktop
  theme's button face covered it, so a pressed icon button lost its icon in light
  themes.

- Show `Snackbar` as a toast at the top right with an always visible × button.
  Open toasts stack without covering each other, stay above dialogs and leave
  taps, Escape and Back to the page. Add `closeLabel` and `onAction`, and let a
  toast without `onClose` follow a condition until it is dismissed. The component
  loads its own `snackbar.css`, which keeps both buttons readable on hover. Both
  buttons are 48px high on every platform. An app's paragraph rules no longer
  restyle the message.

- Pin `icons 0da7d4c2`, `react d7d4f17d`, `theme 0eaa15d9`, `ui b7a9c34d`.

- Pin `icons e25af259`, `react 8f01423e`, `theme 38b50a5f`, `ui 2d5513a9`.

- Resolve open Popper anchors during layout so initial placement and anchor changes use the mounted element’s bounds.

- Pin React and Material controls to the same UI dependency graph.

- Align shared UI dependency revisions with the persistent floating surface API.

- Forward LinearProgress frame callbacks onto its existing host. Keep the
  indeterminate clock running before the caller callback and preserve its refresh.

- Include selection styling in the Material facade and retain 20px selection
  glyphs inside 44px control rows.

- Share scalar progress calculations between the numeric API and live controls,
  avoiding temporary progress objects for each style and accessibility binding.

- Size form fields including their padding and borders so full-width inputs fit when focused.

- Pass text limits, numeric constraints and spell checking options to the underlying
  Material input. Declare ButtonBase titles and styles for TypeScript callers.

- Match Material UI capitalization for button and tab labels, including
  Chromium accessibility names and dialog and snackbar actions.

- Forward DOM props and nonempty ARIA and data attributes without scanning C
  strings for every prop during rendering.

- Declare BSD-3-Clause in the package manifest and include the license in the package.

- Follow Material UI keyboard behavior in tabs (arrow, Home and End focus with
  manual activation), menus (typeahead and Tab dismissal), autocomplete
  (highlight, Escape and Enter) and toggle buttons. Report close reasons from
  popovers, menus and snackbars, keep closed modals, drawers and poppers
  mounted on request, clear ratings, describe children with tooltips, add
  first and last pagination buttons and ellipsis items, mark step buttons as
  tabs with error and custom icons, and give disabled buttons a tab index of
  -1.

- Match Material UI in more components: table roles, sticky headers and custom
  row groups, first and last table page buttons, collapsed breadcrumbs, avatar
  image fallbacks, alert close buttons, deletable chips, disabled button
  groups, vertical dividers, aligned and gutterless list items, unwrapped list
  and card header text, icon sizes, required control labels, reserved helper
  lines and quilted image row heights. Pass ARIA and data attributes through,
  and activate role buttons with Enter and Space.

- Support `color="inherit"` on Material buttons, as inside an app bar. Keep
  disabled text, outlined and icon buttons transparent like Material UI.

- Resolve plain text field validation and descriptions once per render. Keep
  live validation callbacks and password visibility controls interactive.

- Share one Material element builder across component families and skip absent
  field attributes when rendering forms.

- Honor grid spacing, small chips, form label values and full-width text fields
  with boolean error states and separate helper text.

- Bind mapped and nested actions as they render in Material navigation,
  tabs and toggle groups. Keep each original click callback across redraws.

- Support `startIcon` and `endIcon` in Material buttons.

- Forward Material keyboard, pointer, selection and action title attributes to
  the native controls. Keep keyed actions stable when their order changes.

- Bind carousel gestures with constant event names so rebuilding the carousel
  no longer allocates a pointer table and decodes the names on every render.

- Let carousels suggest packaged images to prepare for direct jumps to
  slides outside the current strip with the optional `preloadImages` prop.

- Read the tab list and selection once per render. Resolve keyboard focus
  across enabled tabs in one pass.

- Add a controlled carousel with swipes, keyboard and button navigation,
  a position indicator, reduced motion and transitions between slides.
  Preserve selected tab styling under GTK.

- Connect stateful Material controls to ZX component frames. Add JSX input
  forwarding for autocomplete, menu keyboard navigation, swipe gestures,
  browser portals and measured popper placement.

- Share Material TSX layout, action and form primitives across cards, lists,
  tables, dialogs, navigation, responsive grids and selection controls.

- Add the Material component entry for TSX applications. Share attribute
  forwarding between forms, selection controls and the new components.

- Compile all public theme and widget entries to portable ZX. Indeterminate
  progress uses the shared UI animation clock.

- Share the Color module's C RGB formatter when mixing palette colors, so the
  native UI no longer requires the retired Color provider.
