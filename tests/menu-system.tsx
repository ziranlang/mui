import "../navigation.css";
import "../foundation.css";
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
  <window title="MUI system menu" w={720} h={300}>
    <main
      onKeyDown={(event) => {
        console.log("parent " + event.key);
        return false;
      }}
      className={appearance.className}
      style={appearance.style}
    >
      <Menu
        id="file"
        label={() => "File"}
        open={() => open.value}
        onOpenChange={(value) => {
          open.value = value;
        }}
        items={() => [
          {
            id: "new",
            label: "New",
            hint: "Create",
            submenu: () => {
              console.log("load");
              return [
                {
                  id: "folder",
                  label: "Folder",
                  accessKey: "F",
                  accelerator: "Ctrl+Shift+N",
                  hint: "Create a folder"
                },
                { id: "file", label: "File", disabled: true, accessKey: "i" }
              ];
            }
          },
          {
            id: "save",
            label: "Save",
            accessKey: "S",
            accelerator: "Ctrl+S",
            hint: "Save changes"
          },
          { id: "hidden", label: "Hidden", accessKey: "i", kind: "checkbox", checked: true },
          { id: "list", label: "List", accessKey: "I", kind: "radio", checked: true },
          { id: "icons", label: "Icons", accessKey: "i", disabled: true, kind: "radio", checked: false }
        ]}
        onHint={(text) => console.log("hint " + text)}
        onSelect={(id) => console.log(id)}
      />
    </main>
  </window>
);
