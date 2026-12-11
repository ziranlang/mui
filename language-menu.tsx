import { native } from "ziran";

import { Icon } from "../icons/icon";

import { languageCodes, languageNames, languageDirections } from "../i18n/languages";

import "../text/ascii";

import { Popover } from "../ui/popover";
import type { PopoverProps } from "../ui/popover";

import type { Element } from "ziran";

import type { MenuItem } from "./menu";

import "./language-menu.css";

interface LanguageMenuProps {
  id: string;
  label: () => string;
  value: () => number;
  onChange: (index: number) => void;
  disabled?: () => boolean;
}

const create: (
  props: LanguageMenuProps,
  providers: {
    Popover: (props: PopoverProps) => Element;
    Icon: (props: {
      id: () => number;
      size?: number;
      label?: () => string;
      color?: () => string;
    }) => Element;
    codes: string[];
    names: string[];
    directions: ("ltr" | "rtl")[];
  }
) => Element = native("mui.LanguageMenu");
const providers = {
  Popover,
  Icon,
  codes: languageCodes,
  names: languageNames,
  directions: languageDirections
};

export function LanguageMenu(props: LanguageMenuProps): Element {
  return create(props, providers);
}
