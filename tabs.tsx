import { native } from "ziran";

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

export const Tabs: (props: TabsProps) => Element = native("mui.Tabs");

export const TabPanel: (props: TabPanelProps) => Element = native("mui.TabPanel");
