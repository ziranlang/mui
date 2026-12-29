import { mui_pages, mui_filter_options } from "./options.c";
import { useControlled } from "./hooks";

export { getOpenInteractionType } from "./options.c";
export const createFilterOptions = mui_filter_options as <T = string>(config?: {
  ignoreCase?: boolean;
  ignoreAccents?: boolean;
  limit?: number;
  trim?: boolean;
  matchFrom?: "start" | "any";
  stringify?: (value: T) => string;
}) => (
  options: T[],
  state: { inputValue: string; getOptionLabel: (value: T) => string }
) => T[];

export function usePagination(props: any = {}) {
  const state = useControlled<number>({
    controlled: props.page,
    default: props.defaultPage ?? 1,
    name: "usePagination"
  });
  return mui_pages(props, state);
}
