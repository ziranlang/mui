import { native } from "ziran";

import type { Element } from "ziran";

import "./accordion.css";

interface AccordionProps {
  id: string;
  label: () => string;
  expanded: () => boolean;
  onChange: (expanded: boolean) => void;
  disabled?: () => boolean;
  children?: unknown;
}

export const Accordion: (props: AccordionProps) => Element = native("mui.Accordion");
