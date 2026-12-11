import { mui_accordion } from "./controls.c";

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

export const Accordion = mui_accordion as (props: AccordionProps) => Element;
