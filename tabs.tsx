import { mui_tabs, mui_tab_panel } from "./tabs.c";

import type { Element } from "ziran";

import type { KeyEvent } from "ziran";

export interface TabItem {
  id: string;
  label: string;
  disabled?: boolean;
}

interface TabsProps {
  id: string;
  label: () => string;
  items: () => TabItem[];
  value: () => string;
  onChange: (value: string) => void;
  orientation?: "horizontal" | "vertical";
  activation?: "automatic" | "manual";
}

interface TabPanelProps {
  tabs: string;
  value: string;
  selected: () => string;
  children?: unknown;
}

export const Tabs = mui_tabs as (props: TabsProps) => Element;

export const TabPanel = mui_tab_panel as (props: TabPanelProps) => Element;
