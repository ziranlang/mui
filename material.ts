import type { Element } from "ziran";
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
  mui_stack,
  mui_typography
} from "./material.c";
import { mui_text_field } from "./forms.c";
import "./forms.css";
import "./palette.css";
import "./foundation.css";
import "./typography.css";
import "./controls.css";
import "./surfaces.css";
import "./layout.css";

interface CommonProps {
  id?: string;
  role?: string;
  className?: string;
  children?: unknown;
  onClick?: () => void;
}

type Color = "primary" | "secondary" | "success" | "error" | "info" | "warning";

interface AlertProps extends CommonProps {
  severity?: "success" | "error" | "info" | "warning";
  variant?: "standard" | "outlined" | "filled";
}

interface ChipProps extends CommonProps {
  label: string;
  color?: Color;
}

interface TextFieldProps {
  id: string;
  label: string;
  value: string;
  name?: string;
  type?: "text" | "password" | "email" | "url" | "tel" | "search";
  placeholder?: string;
  disabled?: boolean;
  required?: boolean;
  helperText?: string;
  onChange?: (event: { target: { value: string; id: string; name?: string } }) => void;
}

interface ButtonProps extends CommonProps {
  variant?: "text" | "outlined" | "contained";
  type?: "button" | "submit" | "reset";
  color?: Color;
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
  component?: Heading | "p" | "span" | "div";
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
export const Avatar = mui_avatar as (props: CommonProps) => Element;
export const Chip = mui_chip as (props: ChipProps) => Element;
export const List = mui_list as (props: CommonProps) => Element;
export const ListItem = mui_list_item as (props: CommonProps) => Element;
export const Box = mui_box as (props: CommonProps) => Element;
export const Button = mui_button as (props: ButtonProps) => Element;
export const Card = mui_card as (props: SurfaceProps) => Element;
export const Divider = mui_divider as (props: CommonProps) => Element;
export const Paper = mui_paper as (props: SurfaceProps) => Element;
export const Stack = mui_stack as (props: StackProps) => Element;
export const TextField = mui_text_field as (props: TextFieldProps) => Element;
export const Typography = mui_typography as (props: TypographyProps) => Element;
