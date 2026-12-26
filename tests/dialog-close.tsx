import { signal } from "ziran";
import { Dialog, DialogContent } from "../material";

const disabled = signal(false);

function dialog() {
  return (
    <Dialog
      open
      disableEscapeKeyDown={disabled.value}
      onClose={(_event, reason) => {
        console.log(reason);
        if (reason === "escapeKeyDown") disabled.value = true;
      }}
    >
      <DialogContent>Inside</DialogContent>
    </Dialog>
  );
}

export default () => (
  <window title="MUI dialog close reasons" w={800} h={600}>
    {dialog()}
  </window>
);
