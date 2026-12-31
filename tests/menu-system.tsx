import { signal } from "ziran";
import { Menu } from "../menu";
import { fromSystemTheme, systemTheme } from "../system";

const appearance = systemTheme();
const result = appearance.result.value;
if (
  result.state !== "ready" ||
  !appearance.ready() ||
  fromSystemTheme(result.theme)?.style !== appearance.style()
) {
  throw new Error("Expected the desktop theme on startup");
}
console.log(appearance.className());
const open = signal(false);

export default () => (
  <window title="MUI system menu" w={400} h={300}>
    <main className={appearance.className} style={appearance.style}>
      <Menu
        id="file"
        label={() => "File"}
        open={() => open.value}
        onOpenChange={(value) => {
          open.value = value;
        }}
        items={() => [
          { id: "new", label: "New" },
          { id: "save", label: "Save" }
        ]}
        onSelect={(id) => console.log(id)}
      />
    </main>
  </window>
);
