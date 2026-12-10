import { native } from "ziran";

import "../text/ascii";

import "../ui/popover";

import type { Element } from "ziran";

import type { KeyEvent } from "ziran";

import type { PopoverPlacement } from "../ui/popover";

export interface MenuItem {
  id: string;
  label: string;
  disabled?: boolean;
  kind?: "action" | "checkbox" | "radio" | "separator";
  checked?: boolean;
  lang?: string;
  dir?: "ltr" | "rtl";
}

interface MenuProps {
  id: string;
  label: () => string;
  items: () => MenuItem[];
  open: () => boolean;
  onOpenChange: (open: boolean) => void;
  onSelect: (id: string) => void;
  disabled?: () => boolean;
  trigger?: () => Element;
  placement?: PopoverPlacement;
  width?: number | (() => number);
  maxHeight?: number | (() => number);
  className?: string;
  triggerClassName?: string;
}

export const Menu: (props: MenuProps) => Element = native("mui.Menu");
