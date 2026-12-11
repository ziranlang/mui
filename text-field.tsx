import { mui_text_field } from "./forms.c";
import type { Element } from "ziran";
import "./forms.css";

export interface TextFieldProps {
  id: string;
  label: () => string;
  value: () => string;
  onInput: (value: string) => void;
  type?: "text" | "password" | "email" | "url" | "tel" | "search";
  name?: string;
  autoComplete?: string;
  inputMode?: string;
  placeholder?: () => string;
  helperText?: () => string;
  error?: () => string;
  disabled?: () => boolean;
  readOnly?: () => boolean;
  required?: boolean;
  maxLength?: number;
  /** Password reveal is opt-in; supply translated labels in localized apps. */
  reveal?: boolean;
  showLabel?: () => string;
  hideLabel?: () => string;
}

export const TextField = mui_text_field as (props: TextFieldProps) => Element;
