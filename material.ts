import { controlScope, radioScope } from "./form-context";

export { useFormControl, useRadioGroup } from "./form-context";
import {
  mat_label_root,
  mat_slider_root,
  mat_slider_thumb,
  mat_slider_rail,
  mat_slider_track,
  mat_slider_mark,
  mat_slider_mark_label,
  mat_slider_value_label
} from "./slots.c";
import "./slots.css";
import type { ClickEvent, Element, KeyEvent, PointerEvent } from "ziran";
import {
  mui_alert,
  mui_avatar,
  mui_chip,
  mui_list,
  mui_list_item,
  mui_box,
  mui_button,
  mui_card,
  mui_divider,
  mui_paper,
  mat_popover_paper,
  mui_stack,
  mui_typography
} from "./material.c";
import { mui_text_field } from "./forms.c";
import "./forms.css";
import "./palette.css";
import "./foundation.css";
import "./typography.css";
import "./controls.css";
import "./selection.css";
import "./surfaces.css";
import "./layout.css";
import "./material.css";

interface CommonProps {
  id?: string;
  role?: string;
  className?: string;
  children?: unknown;
  key?: string | number;
  onClick?: (event: ClickEvent) => void;
  onKeyDown?: (event: KeyEvent) => boolean | void;
  onPointerDown?: (event: PointerEvent) => void;
  onPointerMove?: (event: PointerEvent) => boolean | void;
  onPointerUp?: (event: PointerEvent) => void;
  onPointerCancel?: (event: PointerEvent) => void;
}

type Color = "primary" | "secondary" | "success" | "error" | "info" | "warning";

interface AlertProps extends CommonProps {
  severity?: "success" | "error" | "info" | "warning";
  variant?: "standard" | "outlined" | "filled";
  action?: unknown;
  onClose?: (event: any) => void;
}

interface ListItemProps extends CommonProps {
  alignItems?: "center" | "flex-start";
  disableGutters?: boolean;
}

interface DividerProps extends CommonProps {
  orientation?: "horizontal" | "vertical";
  flexItem?: boolean;
}

interface AvatarProps extends CommonProps {
  src?: string;
  alt?: string;
}

interface ChipProps extends CommonProps {
  size?: "small" | "medium";
  label: string;
  color?: Color;
  tabIndex?: number;
  onDelete?: (event: any) => void;
}

interface TextFieldProps {
  id: string;
  label: string;
  value?: string;
  error?: boolean;
  fullWidth?: boolean;
  name?: string;
  type?: "text" | "password" | "email" | "url" | "tel" | "search";
  placeholder?: string;
  disabled?: boolean;
  required?: boolean;
  helperText?: string;
  onKeyDown?: (event: KeyEvent) => boolean | void;
  onChange?: (event: { target: { value: string; id: string; name?: string } }) => void;
}

interface ButtonProps extends CommonProps {
  title?: string;
  startIcon?: Element;
  endIcon?: Element;
  variant?: "text" | "outlined" | "contained";
  type?: "button" | "submit" | "reset";
  color?: Color | "inherit";
  size?: "small" | "medium" | "large";
  disabled?: boolean;
  fullWidth?: boolean;
}

interface SurfaceProps extends CommonProps {
  variant?: "elevation" | "outlined";
  elevation?: number;
  square?: boolean;
}

interface StackProps extends CommonProps {
  direction?: "row" | "column" | "row-reverse" | "column-reverse";
  spacing?: number;
}

type Heading = "h1" | "h2" | "h3" | "h4" | "h5" | "h6";

interface TypographyProps extends CommonProps {
  style?: string;
  component?: string;
  variant?:
    | Heading
    | "body1"
    | "body2"
    | "subtitle1"
    | "subtitle2"
    | "caption"
    | "button"
    | "overline";
}

export const Alert = mui_alert as (props: AlertProps) => Element;
export const Avatar = mui_avatar as (props: AvatarProps) => Element;
export const Chip = mui_chip as (props: ChipProps) => Element;
export const List = mui_list as (props: CommonProps) => Element;
export const ListItem = mui_list_item as (props: ListItemProps) => Element;
export const Box = mui_box as (props: CommonProps) => Element;
export const Button = mui_button as (props: ButtonProps) => Element;
export const Card = mui_card as (props: SurfaceProps) => Element;
export const Divider = mui_divider as (props: DividerProps) => Element;
export const Paper = mui_paper as (props: SurfaceProps) => Element;
export const Stack = mui_stack as (props: StackProps) => Element;
export const TextField = mui_text_field as (props: TextFieldProps) => Element;
export const Typography = mui_typography as (props: TypographyProps) => Element;

// Material component families
import { mat_autocomplete } from "./material-autocomplete.c";
import {
  mat_accordion_summary,
  mat_accordion,
  mat_pagination,
  mat_tab_scroll_button,
  mat_rating,
  mat_select
} from "./material-controls.c";
import {
  mat_speed_dial_icon,
  mat_speed_dial_action,
  mat_speed_dial
} from "./material-dial.c";
import {
  mat_circular_progress,
  mat_linear_progress,
  mat_fade,
  mat_grow,
  mat_zoom,
  mat_slide,
  mat_tooltip,
  mat_popover,
  mat_menu_item,
  mat_menu_list,
  mat_menu,
  mat_popper
} from "./material-feedback.c";
import {
  mat_input,
  mat_input_base,
  mat_outlined_input,
  mat_filled_input,
  mat_checkbox,
  mat_radio,
  mat_switch,
  mat_form_group,
  mat_form_control_label,
  mat_form_label,
  mat_input_label,
  mat_form_helper_text,
  mat_input_adornment,
  mat_slider,
  mat_native_select,
  mat_textarea_autosize
} from "./material-forms.c";
import {
  mat_container,
  mat_toolbar,
  mat_app_bar,
  mat_grid,
  mat_scoped_css_baseline,
  mat_button_base,
  mat_icon_button,
  mat_fab,
  mat_button_group,
  mat_link,
  mat_icon,
  mat_svg_icon,
  mui_named,
  mat_image_list,
  mat_image_list_item,
  mat_image_list_item_bar
} from "./material-layout.c";
import {
  mat_tab,
  mat_tabs,
  mat_toggle_button,
  mat_toggle_button_group,
  mat_bottom_navigation,
  mat_bottom_navigation_action,
  mat_pagination_item
} from "./material-navigation.c";
import {
  mat_dialog,
  mat_modal,
  mat_drawer,
  mat_backdrop,
  mat_collapse,
  mat_no_ssr,
  mat_click_away_listener,
  mat_portal,
  mat_swipeable_drawer
} from "./material-overlays.c";
import {
  mat_step_icon,
  mat_step_label,
  mat_step_button,
  mat_step_content,
  mat_step_connector,
  mat_step,
  mat_stepper,
  mat_mobile_stepper
} from "./material-steps.c";
import {
  mat_global_styles,
  mat_css_baseline,
  mat_init_color_scheme_script
} from "./material-styles.c";
import {
  mat_card_actions,
  mat_accordion_actions,
  mat_dialog_actions,
  mat_card_action_area,
  mat_card_content,
  mat_card_header,
  mat_card_media,
  mat_accordion_details,
  mat_dialog_title,
  mat_dialog_content,
  mat_dialog_content_text,
  mat_alert_title,
  mat_snackbar_content,
  mat_snackbar,
  mat_avatar_group,
  mat_badge,
  mat_breadcrumbs,
  mat_list_item_avatar,
  mat_list_item_icon,
  mat_list_item_secondary_action,
  mat_list_subheader,
  mat_list_item_button,
  mat_list_item_text,
  mat_skeleton
} from "./material-surfaces.c";
import {
  mat_table,
  mat_table_container,
  mat_table_body,
  mat_table_footer,
  mat_table_row,
  mat_table_head,
  mat_table_cell,
  mat_table_sort_label,
  mat_table_pagination_actions,
  mat_table_pagination
} from "./material-table.c";

interface MaterialProps extends CommonProps {
  component?: string;
  tabIndex?: number;
  disabled?: boolean;
  href?: string;
  type?: string;
}

interface FieldProps extends MaterialProps {
  inputProps?: {
    maxLength?: number;
    min?: number;
    max?: number;
    step?: number;
    spellCheck?: boolean;
  };
  name?: string;
  value?: string | number;
  defaultValue?: string | number;
  checked?: boolean;
  defaultChecked?: boolean;
  indeterminate?: boolean;
  row?: boolean;
  placeholder?: string;
  required?: boolean;
  error?: boolean;
  readOnly?: boolean;
  autoComplete?: string;
  startAdornment?: unknown;
  endAdornment?: unknown;
  label?: unknown;
  min?: number;
  max?: number;
  step?: number;
  onChange?: (event: any, value: any) => void;
}

interface AutocompleteProps extends MaterialProps {
  options: readonly unknown[];
  renderInput: (params: any) => Element;
  getOptionLabel?: (option: any) => string;
  noOptionsText?: unknown;
  inputValue?: string;
  value?: unknown;
  open?: boolean;
  onInputChange?: (event: any, text: string, reason: string) => void;
  onChange?: (event: any, value: any, reason: string) => void;
}

interface AccordionSummaryProps extends MaterialProps {
  expandIcon?: unknown;
}

interface AccordionProps extends MaterialProps {
  expanded?: boolean;
  defaultExpanded?: boolean;
  onChange?: (event: any, expanded: boolean) => void;
}

interface PaginationProps extends MaterialProps {
  page?: number;
  defaultPage?: number;
  count?: number;
  onChange?: (event: any, page: number) => void;
  showFirstButton?: boolean;
  showLastButton?: boolean;
}

interface TabScrollButtonProps extends MaterialProps {
  direction: "left" | "right";
  orientation?: "horizontal" | "vertical";
}

interface RatingProps extends MaterialProps {
  value?: number;
  defaultValue?: number;
  max?: number;
  readOnly?: boolean;
  name?: string;
  emptyLabelText?: string;
  onChange?: (event: any, rating: number | null) => void;
}

interface SelectProps extends MaterialProps {
  value?: unknown;
  defaultValue?: unknown;
  name?: string;
  onChange?: (event: any, child: any) => void;
}

interface SpeedDialIconProps extends MaterialProps {
  icon?: unknown;
  openIcon?: unknown;
  open?: boolean;
}

interface SpeedDialActionProps extends MaterialProps {
  icon?: unknown;
  title?: string;
  slotProps?: { tooltip?: { title?: string } };
}

interface SpeedDialProps extends MaterialProps {
  open?: boolean;
  icon?: unknown;
  ariaLabel: string;
  direction?: "up" | "down" | "left" | "right";
  onOpen?: (event: any, reason: string) => void;
  onClose?: (event: any, reason: string) => void;
}

interface CircularProgressProps extends MaterialProps {
  variant?: "determinate" | "indeterminate";
  value?: number;
  size?: number;
  thickness?: number;
}

interface FadeProps extends MaterialProps {
  in?: boolean;
  timeout?: number;
  unmountOnExit?: boolean;
  direction?: "up" | "down" | "left" | "right";
}

interface TooltipProps extends MaterialProps {
  title: unknown;
  open?: boolean;
  describeChild?: boolean;
}

interface PopoverProps extends MaterialProps {
  open?: boolean;
  anchorReference?: "anchorPosition";
  anchorPosition?: { top: number; left: number };
  autoFocus?: boolean;
  onClose?: (event: any, reason: string) => void;
}

interface MenuItemProps extends MaterialProps {
  value?: unknown;
}

interface MenuListProps extends MaterialProps {
  autoFocusItem?: boolean;
}

interface PopperProps extends MaterialProps {
  open: boolean;
  anchorEl: string | { id: string } | (() => { id: string } | null);
  placement?:
    | "top"
    | "bottom"
    | "left"
    | "right"
    | "top-start"
    | "top-end"
    | "bottom-start"
    | "bottom-end"
    | "left-start"
    | "left-end"
    | "right-start"
    | "right-end";
  disablePortal?: boolean;
}

interface FormGroupProps extends MaterialProps {
  row?: boolean;
}

interface FormControlProps extends MaterialProps {
  error?: boolean;
  required?: boolean;
  shrink?: boolean;
  htmlFor?: string;
}

interface FormControlLabelProps extends MaterialProps {
  value?: string | number;
  label?: unknown;
  control: Element;
  required?: boolean;
}

interface InputAdornmentProps extends MaterialProps {
  position: "start" | "end";
  disablePointerEvents?: boolean;
}

interface TextareaAutosizeProps extends MaterialProps {
  maxLength?: number;
  minRows?: number;
  maxRows?: number;
  style?: string | Record<string, string | number>;
  value?: string;
  defaultValue?: string;
  name?: string;
  placeholder?: string;
  onChange?: (event: any) => void;
}

interface ContainerProps extends MaterialProps {
  disableGutters?: boolean;
  maxWidth?: "xs" | "sm" | "md" | "lg" | "xl" | false;
}

interface ToolbarProps extends MaterialProps {
  variant?: "dense" | "regular";
  disableGutters?: boolean;
}

interface AppBarProps extends MaterialProps {
  position?: "fixed" | "absolute" | "relative" | "static" | "sticky";
}

interface GridProps extends MaterialProps {
  spacing?: number;
  container?: boolean;
  columns?: number;
  size?: number | "grow" | "auto";
}

interface FabProps extends MaterialProps {
  size?: "small" | "medium" | "large";
  variant?: "circular" | "extended";
}

interface ButtonGroupProps extends MaterialProps {
  orientation?: "horizontal" | "vertical";
}

interface LinkProps extends MaterialProps {
  underline?: "hover" | "always" | "none";
  target?: string;
  rel?: string;
  download?: string;
}

interface IconProps extends MaterialProps {
  fontSize?: "small" | "medium" | "large" | "inherit";
}

interface SvgIconProps extends MaterialProps {
  titleAccess?: string;
  viewBox?: string;
}

interface ImageListProps extends MaterialProps {
  cols?: number;
  gap?: number;
  rowHeight?: number | "auto";
  variant?: "standard" | "quilted" | "masonry" | "woven";
}

interface ImageListItemProps extends MaterialProps {
  cols?: number;
  rows?: number;
}

interface ImageListItemBarProps extends MaterialProps {
  title?: unknown;
  subtitle?: unknown;
  actionIcon?: unknown;
  position?: "below" | "top" | "bottom";
}

interface TabProps extends MaterialProps {
  title?: string;
  label?: unknown;
  icon?: unknown;
  value?: unknown;
  selected?: boolean;
  showLabel?: boolean;
  onChange?: (event: any, value: any) => void;
}

interface TabsProps extends MaterialProps {
  value?: unknown;
  onChange?: (event: any, value: any) => void;
  exclusive?: boolean;
}

interface PaginationItemProps extends MaterialProps {
  page?: number;
  selected?: boolean;
  type?:
    "page" | "first" | "last" | "next" | "previous" | "start-ellipsis" | "end-ellipsis";
}

interface DialogProps extends MaterialProps {
  open?: boolean;
  keepMounted?: boolean;
  disableEscapeKeyDown?: boolean;
  onClose?: (event: any, reason: string) => void;
  anchor?: "left" | "right" | "top" | "bottom";
  variant?: "temporary" | "permanent" | "persistent";
}

interface BackdropProps extends MaterialProps {
  open?: boolean;
  invisible?: boolean;
}

interface CollapseProps extends MaterialProps {
  in?: boolean;
  unmountOnExit?: boolean;
  collapsedSize?: number | string;
  orientation?: "horizontal" | "vertical";
}

interface NoSsrProps extends MaterialProps {
  defer?: boolean;
  fallback?: unknown;
}

interface ClickAwayListenerProps extends MaterialProps {
  onClickAway: (event: any) => void;
  mouseEvent?: false | "onClick" | "onMouseDown" | "onMouseUp";
}

interface PortalProps extends MaterialProps {
  disablePortal?: boolean;
}

interface SwipeableDrawerProps extends MaterialProps {
  open: boolean;
  onOpen: (event: any) => void;
  onClose: (event: any) => void;
  anchor?: "left" | "right" | "top" | "bottom";
  swipeAreaWidth?: number;
  disableSwipeToOpen?: boolean;
}

interface StepIconProps extends MaterialProps {
  icon: unknown;
  active?: boolean;
  completed?: boolean;
  error?: boolean;
}

interface StepLabelProps extends MaterialProps {
  optional?: unknown;
  icon?: unknown;
  error?: boolean;
}

interface StepProps extends MaterialProps {
  active?: boolean;
  completed?: boolean;
  expanded?: boolean;
}

interface StepperProps extends MaterialProps {
  activeStep?: number;
  orientation?: "vertical" | "horizontal";
  connector?: unknown;
  nonLinear?: boolean;
}

interface MobileStepperProps extends MaterialProps {
  steps: number;
  activeStep?: number;
  variant?: "text" | "dots" | "progress";
  position?: "top" | "bottom" | "static";
  backButton: unknown;
  nextButton: unknown;
}

interface GlobalStylesProps extends MaterialProps {
  styles: string | Record<string, Record<string, string | number>>;
}

interface InitColorSchemeScriptProps extends MaterialProps {
  attribute?: string;
  defaultMode?: "light" | "dark" | "system";
  modeStorageKey?: string;
  colorSchemeStorageKey?: string;
  nonce?: string;
}

interface CardActionsProps extends MaterialProps {
  disableSpacing?: boolean;
}

interface CardHeaderProps extends MaterialProps {
  disableTypography?: boolean;
  avatar?: unknown;
  title?: unknown;
  subheader?: unknown;
  action?: unknown;
}

interface CardMediaProps extends MaterialProps {
  image?: string;
  src?: string;
  alt?: string;
  title?: string;
}

interface DialogContentProps extends MaterialProps {
  dividers?: boolean;
}

interface SnackbarContentProps extends MaterialProps {
  message?: unknown;
  action?: unknown;
  open?: boolean;
  anchorOrigin?: {
    horizontal: "left" | "right" | "center";
    vertical: "top" | "bottom";
  };
  onClose?: (event: any, reason: string) => void;
}

interface AvatarGroupProps extends MaterialProps {
  max?: number;
  total?: number;
}

interface BadgeProps extends MaterialProps {
  badgeContent?: unknown;
  max?: number;
  showZero?: boolean;
  invisible?: boolean;
  variant?: "dot" | "standard";
}

interface BreadcrumbsProps extends MaterialProps {
  separator?: unknown;
  maxItems?: number;
  itemsBeforeCollapse?: number;
  itemsAfterCollapse?: number;
  expandText?: string;
}

interface ListSubheaderProps extends MaterialProps {
  disableSticky?: boolean;
}

interface ListItemTextProps extends MaterialProps {
  disableTypography?: boolean;
  primary?: unknown;
  secondary?: unknown;
}

interface SkeletonProps extends MaterialProps {
  width?: number | string;
  height?: number | string;
  variant?: "text" | "rounded" | "circular" | "rectangular";
  animation?: false | "pulse";
}

interface TableRowProps extends MaterialProps {
  hover?: boolean;
}

interface TableCellProps extends MaterialProps {
  align?: "left" | "right" | "center" | "justify" | "inherit";
  sortDirection?: "asc" | "desc" | false;
  scope?: string;
  colSpan?: number;
  rowSpan?: number;
  headers?: string;
}

interface TableSortLabelProps extends MaterialProps {
  active?: boolean;
  direction?: "asc" | "desc";
  hideSortIcon?: boolean;
}

interface TablePaginationActionsProps extends MaterialProps {
  page: number;
  rowsPerPage: number;
  count: number;
  getItemAriaLabel?: (type: string) => string;
  onPageChange: (event: any, page: number) => void;
  showFirstButton?: boolean;
  showLastButton?: boolean;
}

export const Autocomplete = mat_autocomplete as (props: AutocompleteProps) => Element;
export const AccordionSummary = mat_accordion_summary as (
  props: AccordionSummaryProps
) => Element;
export const Accordion = mat_accordion as (props: AccordionProps) => Element;
export const Pagination = mat_pagination as (props: PaginationProps) => Element;
export const TabScrollButton = mat_tab_scroll_button as (
  props: TabScrollButtonProps
) => Element;
export const Rating = mat_rating as (props: RatingProps) => Element;
export const Select = /* @__PURE__ */ mui_named(mat_select, "Select") as (
  props: SelectProps
) => Element;
export const SpeedDialIcon = /* @__PURE__ */ mui_named(
  mat_speed_dial_icon,
  "SpeedDialIcon"
) as (props: SpeedDialIconProps) => Element;
export const SpeedDialAction = mat_speed_dial_action as (
  props: SpeedDialActionProps
) => Element;
export const SpeedDial = mat_speed_dial as (props: SpeedDialProps) => Element;
export const CircularProgress = mat_circular_progress as (
  props: CircularProgressProps
) => Element;
export const LinearProgress = mat_linear_progress as (
  props: CircularProgressProps
) => Element;
export const Fade = mat_fade as (props: FadeProps) => Element;
export const Grow = mat_grow as (props: FadeProps) => Element;
export const Zoom = mat_zoom as (props: FadeProps) => Element;
export const Slide = mat_slide as (props: FadeProps) => Element;
export const Tooltip = mat_tooltip as (props: TooltipProps) => Element;
export const Popover = mat_popover as (props: PopoverProps) => Element;
export const MenuItem = mat_menu_item as (props: MenuItemProps) => Element;
export const MenuList = mat_menu_list as (props: MenuListProps) => Element;
export const Menu = mat_menu as (props: PopoverProps) => Element;
export const Popper = mat_popper as (props: PopperProps) => Element;
export const Input = /* @__PURE__ */ mui_named(mat_input, "Input") as (
  props: FieldProps
) => Element;
export const InputBase = mat_input_base as (props: FieldProps) => Element;
export const OutlinedInput = /* @__PURE__ */ mui_named(mat_outlined_input, "Input") as (
  props: FieldProps
) => Element;
export const FilledInput = /* @__PURE__ */ mui_named(mat_filled_input, "Input") as (
  props: FieldProps
) => Element;
export const Checkbox = mat_checkbox as (props: FieldProps) => Element;
export const Radio = mat_radio as (props: FieldProps) => Element;
export const Switch = mat_switch as (props: FieldProps) => Element;
export const FormGroup = mat_form_group as (props: FormGroupProps) => Element;
export const FormControl = controlScope as (props: FormControlProps) => Element;
export const RadioGroup = radioScope as (props: FieldProps) => Element;
export const FormControlLabel = mat_form_control_label as (
  props: FormControlLabelProps
) => Element;
export const FormLabel = mat_form_label as (props: FormControlProps) => Element;
export const InputLabel = mat_input_label as (props: FormControlProps) => Element;
export const FormHelperText = mat_form_helper_text as (
  props: FormControlProps
) => Element;
export const InputAdornment = mat_input_adornment as (
  props: InputAdornmentProps
) => Element;
export const Slider = mat_slider as (props: FieldProps) => Element;
export const NativeSelect = /* @__PURE__ */ mui_named(mat_native_select, "Select") as (
  props: FieldProps
) => Element;
export const TextareaAutosize = mat_textarea_autosize as (
  props: TextareaAutosizeProps
) => Element;
export const Container = mat_container as (props: ContainerProps) => Element;
export const Toolbar = mat_toolbar as (props: ToolbarProps) => Element;
export const AppBar = mat_app_bar as (props: AppBarProps) => Element;
export const Grid = /* @__PURE__ */ mui_named(mat_grid, "Grid") as (
  props: GridProps
) => Element;
export const ScopedCssBaseline = mat_scoped_css_baseline as (
  props: MaterialProps
) => Element;
export const ButtonBase = mat_button_base as (
  props: MaterialProps & {
    name?: string;
    title?: string;
    style?: string | Record<string, string | number>;
  }
) => Element;
export const IconButton = mat_icon_button as (
  props: MaterialProps & { title?: string }
) => Element;
export const Fab = mat_fab as (props: FabProps) => Element;
export const ButtonGroup = mat_button_group as (props: ButtonGroupProps) => Element;
export const Link = mat_link as (props: LinkProps) => Element;
export const Icon = /* @__PURE__ */ mui_named(mat_icon, "Icon") as (
  props: IconProps
) => Element;
export const SvgIcon = /* @__PURE__ */ mui_named(mat_svg_icon, "SvgIcon") as (
  props: SvgIconProps
) => Element;
export const ImageList = mat_image_list as (props: ImageListProps) => Element;
export const ImageListItem = mat_image_list_item as (
  props: ImageListItemProps
) => Element;
export const ImageListItemBar = mat_image_list_item_bar as (
  props: ImageListItemBarProps
) => Element;
export const Tab = mat_tab as (props: TabProps) => Element;
export const Tabs = mat_tabs as (props: TabsProps) => Element;
export const ToggleButton = mat_toggle_button as (
  props: TabProps & { when?: boolean }
) => Element;
export const ToggleButtonGroup = mat_toggle_button_group as (
  props: TabsProps
) => Element;
export const BottomNavigation = mat_bottom_navigation as (props: TabsProps) => Element;
export const BottomNavigationAction = mat_bottom_navigation_action as (
  props: TabProps
) => Element;
export const PaginationItem = mat_pagination_item as (
  props: PaginationItemProps
) => Element;
export const Dialog = mat_dialog as (props: DialogProps) => Element;
export const Modal = mat_modal as (props: DialogProps) => Element;
export const Drawer = mat_drawer as (props: DialogProps) => Element;
export const Backdrop = mat_backdrop as (props: BackdropProps) => Element;
export const Collapse = mat_collapse as (props: CollapseProps) => Element;
export const NoSsr = mat_no_ssr as (props: NoSsrProps) => Element;
export const ClickAwayListener = mat_click_away_listener as (
  props: ClickAwayListenerProps
) => Element;
export const Portal = mat_portal as (props: PortalProps) => Element;
export const SwipeableDrawer = mat_swipeable_drawer as (
  props: SwipeableDrawerProps
) => Element;
export const StepIcon = mat_step_icon as (props: StepIconProps) => Element;
export const StepLabel = /* @__PURE__ */ mui_named(mat_step_label, "StepLabel") as (
  props: StepLabelProps
) => Element;
export const StepButton = mat_step_button as (props: MaterialProps) => Element;
export const StepContent = mat_step_content as (props: MaterialProps) => Element;
export const StepConnector = mat_step_connector as (props: MaterialProps) => Element;
export const Step = mat_step as (props: StepProps) => Element;
export const Stepper = mat_stepper as (props: StepperProps) => Element;
export const MobileStepper = mat_mobile_stepper as (
  props: MobileStepperProps
) => Element;
export const GlobalStyles = mat_global_styles as (props: GlobalStylesProps) => Element;
export const CssBaseline = mat_css_baseline as (props: MaterialProps) => Element;
export const InitColorSchemeScript = mat_init_color_scheme_script as (
  props: InitColorSchemeScriptProps
) => Element;
export const CardActions = mat_card_actions as (props: CardActionsProps) => Element;
export const AccordionActions = mat_accordion_actions as (
  props: CardActionsProps
) => Element;
export const DialogActions = mat_dialog_actions as (props: CardActionsProps) => Element;
export const CardActionArea = mat_card_action_area as (props: MaterialProps) => Element;
export const CardContent = mat_card_content as (props: MaterialProps) => Element;
export const CardHeader = mat_card_header as (props: CardHeaderProps) => Element;
export const CardMedia = mat_card_media as (props: CardMediaProps) => Element;
export const AccordionDetails = mat_accordion_details as (
  props: MaterialProps
) => Element;
export const DialogTitle = mat_dialog_title as (props: MaterialProps) => Element;
export const DialogContent = mat_dialog_content as (
  props: DialogContentProps
) => Element;
export const DialogContentText = mat_dialog_content_text as (
  props: MaterialProps
) => Element;
export const AlertTitle = mat_alert_title as (props: MaterialProps) => Element;
export const SnackbarContent = mat_snackbar_content as (
  props: SnackbarContentProps
) => Element;
export const Snackbar = mat_snackbar as (props: SnackbarContentProps) => Element;
export const AvatarGroup = mat_avatar_group as (props: AvatarGroupProps) => Element;
export const Badge = mat_badge as (props: BadgeProps) => Element;
export const Breadcrumbs = mat_breadcrumbs as (props: BreadcrumbsProps) => Element;
export const ListItemAvatar = mat_list_item_avatar as (props: MaterialProps) => Element;
export const ListItemIcon = mat_list_item_icon as (props: MaterialProps) => Element;
export const ListItemSecondaryAction = /* @__PURE__ */ mui_named(
  mat_list_item_secondary_action,
  "ListItemSecondaryAction"
) as (props: MaterialProps) => Element;
export const ListSubheader = mat_list_subheader as (
  props: ListSubheaderProps
) => Element;
export const ListItemButton = mat_list_item_button as (props: MaterialProps) => Element;
export const ListItemText = mat_list_item_text as (props: ListItemTextProps) => Element;
export const Skeleton = mat_skeleton as (props: SkeletonProps) => Element;
export const Table = mat_table as (props: MaterialProps) => Element;
export const TableContainer = mat_table_container as (props: MaterialProps) => Element;
export const TableBody = mat_table_body as (props: MaterialProps) => Element;
export const TableFooter = mat_table_footer as (props: MaterialProps) => Element;
export const TableRow = mat_table_row as (props: TableRowProps) => Element;
export const TableHead = mat_table_head as (props: MaterialProps) => Element;
export const TableCell = mat_table_cell as (props: TableCellProps) => Element;
export const TableSortLabel = mat_table_sort_label as (
  props: TableSortLabelProps
) => Element;
export const TablePaginationActions = mat_table_pagination_actions as (
  props: TablePaginationActionsProps
) => Element;
export const TablePagination = mat_table_pagination as (
  props: TablePaginationActionsProps
) => Element;

export * from "./classes";
export * from "./classes.c";
export * from "./helpers";

interface SliderSlotProps extends MaterialProps {
  ownerState?: { orientation?: "horizontal" | "vertical"; size?: string };
  markActive?: boolean;
  markLabelActive?: boolean;
  open?: boolean;
  value?: unknown;
}

export const PopoverRoot = mat_modal as (props: DialogProps) => Element;
export const PopoverPaper = mat_popover_paper as (props: SurfaceProps) => Element;
export const FormLabelRoot = mat_label_root as (props: FormControlProps) => Element;
export const SliderRoot = mat_slider_root as (props: SliderSlotProps) => Element;
export const SliderThumb = mat_slider_thumb as (props: SliderSlotProps) => Element;
export const SliderRail = mat_slider_rail as (props: SliderSlotProps) => Element;
export const SliderTrack = mat_slider_track as (props: SliderSlotProps) => Element;
export const SliderMark = mat_slider_mark as (props: SliderSlotProps) => Element;
export const SliderMarkLabel = mat_slider_mark_label as (
  props: SliderSlotProps
) => Element;
export const SliderValueLabel = mat_slider_value_label as (
  props: SliderSlotProps
) => Element;

export * from "./manipulate";
export * from "./props";
export * from "./hooks";
export * from "./options";
export * from "./theme-tools";
export * from "./providers";

export { createSvgIcon, isMuiElement } from "./material-layout.c";
export * from "./serialize";
export * from "./init-scheme";
export { ownerDocument, ownerWindow, getActiveElement } from "./document.c";
export * from "./styled";
export * from "./autocomplete";
export * from "./viewport";
export * from "./focus";
export * from "./modal-manager";
