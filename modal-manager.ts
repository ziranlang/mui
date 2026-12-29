// Container membership and scroll locking are independent of the global
// stacking order. Only undo aria-hidden values set by this manager.
interface Modal {
  modalRef: any;
  mount: any;
}

interface Container {
  container: any;
  modals: Modal[];
  hidden: any[];
  restore: (() => void) | null;
}

const excluded = [
  "TEMPLATE",
  "SCRIPT",
  "STYLE",
  "LINK",
  "MAP",
  "META",
  "NOSCRIPT",
  "PICTURE",
  "COL",
  "COLGROUP",
  "PARAM",
  "SLOT",
  "SOURCE",
  "TRACK"
];

function hide(node: any, hidden: boolean) {
  if (hidden) {
    node.setAttribute("aria-hidden", "true");
  } else {
    node.removeAttribute("aria-hidden");
  }
}

function siblings(parent: any, keep: any, hidden: any[]) {
  const children = parent.children;
  for (let i = 0; i < children.length; i++) {
    const child = children[i];
    if (
      child === keep ||
      excluded.includes(child.tagName) ||
      (child.tagName === "INPUT" && child.type === "hidden")
    ) {
      continue;
    }
    if (keep && child.contains(keep)) {
      siblings(child, keep, hidden);
    } else if (child.getAttribute("aria-hidden") !== "true") {
      hide(child, true);
      hidden.push(child);
    }
  }
}

function sync(group: Container) {
  for (const child of group.hidden) {
    hide(child, false);
  }
  group.hidden = [];
  if (group.modals.length) {
    const top = group.modals[group.modals.length - 1].modalRef;
    if (top) {
      hide(top, false);
    }
    siblings(group.container, top, group.hidden);
  }
}

function lock(container: any) {
  const doc = container.ownerDocument,
    win = doc.defaultView;
  const root =
    container.parentNode?.nodeType === 11
      ? doc.body
      : container.parentElement === doc.documentElement &&
          win.getComputedStyle(doc.documentElement).overflowY === "scroll"
        ? doc.documentElement
        : container;
  const saved: any[] = [];
  function set(node: any, key: string, value: string) {
    saved.push([
      node,
      key,
      node.style.getPropertyValue(key),
      node.style.getPropertyPriority(key)
    ]);
    node.style.setProperty(key, value);
  }
  const overflow =
    container === doc.body || container === doc.documentElement
      ? win.innerWidth > doc.documentElement.clientWidth
      : container.scrollHeight > container.clientHeight;
  if (overflow) {
    const size = win.innerWidth - doc.documentElement.clientWidth;
    function pad(node: any) {
      set(
        node,
        "padding-right",
        (parseFloat(win.getComputedStyle(node).paddingRight) || 0) + size + "px"
      );
    }
    pad(container);
    const fixed = doc.querySelectorAll(".mui-fixed");
    for (let i = 0; i < fixed.length; i++) {
      pad(fixed[i]);
    }
  }
  set(root, "overflow", "hidden");
  return () => {
    for (const [node, key, value, priority] of saved) {
      if (value) {
        node.style.setProperty(key, value, priority);
      } else {
        node.style.removeProperty(key);
      }
    }
  };
}

// A program that never reads ModalManager leaves the whole class out.
function modalManager() {
  return class ModalManager {
    containers: Container[] = [];
    modals: Modal[] = [];
    add(modal: Modal, container: any) {
      const known = this.modals.indexOf(modal);
      if (known >= 0) {
        return known;
      }
      const index = this.modals.length;
      this.modals.push(modal);
      let group = this.containers.find((c) => c.container === container);
      if (!group) {
        group = { container, modals: [], hidden: [], restore: null };
        this.containers.push(group);
      }
      group.modals.push(modal);
      sync(group);
      return index;
    }
    mount(modal: Modal, options: any = {}) {
      const group = this.containers.find((c) => c.modals.includes(modal));
      if (group && !group.restore && !options.disableScrollLock) {
        group.restore = lock(group.container);
      }
    }
    remove(modal: Modal, hidden = true) {
      const index = this.modals.indexOf(modal);
      if (index < 0) {
        return -1;
      }
      const group = this.containers.find((c) => c.modals.includes(modal))!;
      this.modals.splice(index, 1);
      group.modals.splice(group.modals.indexOf(modal), 1);
      sync(group);
      if (!group.modals.length) {
        group.restore?.();
        this.containers.splice(this.containers.indexOf(group), 1);
      }
      if (modal.modalRef) {
        hide(modal.modalRef, hidden);
      }
      return index;
    }
    isTopModal(modal: Modal) {
      return this.modals.length > 0 && this.modals[this.modals.length - 1] === modal;
    }
  };
}

export const ModalManager = /* @__PURE__ */ modalManager();
export type ModalManager = InstanceType<typeof ModalManager>;
