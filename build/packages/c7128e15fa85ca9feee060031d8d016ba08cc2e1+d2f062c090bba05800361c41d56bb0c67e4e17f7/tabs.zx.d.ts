export declare const TabPanel: (arg0: { "children"?: unknown; "selected": () => string; "value": string; "tabs": string; }) => import("ziran").Element;
export declare const Tabs: (arg0: { "activation"?: "automatic" | "manual"; "orientation"?: "horizontal" | "vertical"; "onChange": (arg0: string) => void; "value": () => string; "items": () => Array<{ "disabled"?: boolean; "label": string; "id": string; }>; "label": () => string; "id": string; }) => import("ziran").Element;
export type TabItem = { "disabled"?: boolean; "label": string; "id": string; };
