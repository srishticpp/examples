const isNode = (value) => value instanceof Node;

function append(parent, child) {
  if (child === null || child === undefined || child === false) return;
  if (Array.isArray(child)) {
    child.forEach((item) => append(parent, item));
    return;
  }
  parent.append(isNode(child) ? child : document.createTextNode(String(child)));
}

export function h(tag, props = {}, ...children) {
  const element = document.createElement(tag);

  Object.entries(props ?? {}).forEach(([key, value]) => {
    if (value === null || value === undefined || value === false) return;
    if (key === "className") {
      element.className = value;
    } else if (key === "dataset") {
      Object.assign(element.dataset, value);
    } else if (key === "style" && typeof value === "object") {
      Object.assign(element.style, value);
    } else if (key.startsWith("on") && typeof value === "function") {
      element.addEventListener(key.slice(2).toLowerCase(), value);
    } else if (key === "checked" || key === "disabled" || key === "selected") {
      element[key] = Boolean(value);
    } else if (key in element && key !== "form") {
      element[key] = value;
    } else {
      element.setAttribute(key, String(value));
    }
  });

  children.forEach((child) => append(element, child));
  return element;
}

export function mount(target, content) {
  target.replaceChildren();
  append(target, content);
}

export function createStore(initialState) {
  let state = { ...initialState };
  const listeners = new Set();

  return {
    get: () => state,
    set(patch) {
      state = { ...state, ...(typeof patch === "function" ? patch(state) : patch) };
      listeners.forEach((listener) => listener(state));
    },
    subscribe(listener) {
      listeners.add(listener);
      return () => listeners.delete(listener);
    },
  };
}

function encodeBasicAuth(username, password) {
  const bytes = new TextEncoder().encode(`${username}:${password}`);
  let binary = "";
  bytes.forEach((byte) => { binary += String.fromCharCode(byte); });
  return `Basic ${btoa(binary)}`;
}

export async function request(path, options = {}) {
  const {
    method = "GET",
    body,
    headers = {},
    auth,
    signal,
  } = options;
  const startedAt = performance.now();
  const requestHeaders = new Headers(headers);

  if (body !== undefined && !requestHeaders.has("content-type")) {
    requestHeaders.set("content-type", "application/json");
  }
  if (auth?.username) {
    requestHeaders.set("authorization", encodeBasicAuth(auth.username, auth.password ?? ""));
  }

  try {
    const response = await fetch(path, {
      method,
      headers: requestHeaders,
      body: body === undefined
        ? undefined
        : requestHeaders.get("content-type")?.includes("application/json")
          ? JSON.stringify(body)
          : body,
      signal,
    });
    const contentType = response.headers.get("content-type") ?? "";
    const text = await response.text();
    let data = text;

    if (contentType.includes("json") && text) {
      try {
        data = JSON.parse(text);
      } catch {
        data = text;
      }
    }

    return {
      ok: response.ok,
      status: response.status,
      statusText: response.statusText,
      contentType,
      data,
      durationMs: Math.round(performance.now() - startedAt),
    };
  } catch (error) {
    return {
      ok: false,
      status: 0,
      statusText: "Network error",
      contentType: "",
      data: { error: error.message },
      durationMs: Math.round(performance.now() - startedAt),
    };
  }
}

export function formatPayload(value) {
  if (value === "" || value === undefined || value === null) {
    return value === null ? "null" : "(empty response)";
  }
  if (typeof value === "string") return value;
  return JSON.stringify(value, null, 2);
}

export function toast(message, type = "success") {
  const region = document.querySelector("#toast-region");
  const item = h("div", { className: `toast ${type === "error" ? "error" : ""}` }, message);
  region.append(item);
  window.setTimeout(() => item.remove(), 3600);
}

export function responseView(result, title = "Response") {
  if (!result) {
    return h("section", { className: "card response-panel" },
      h("div", { className: "response-toolbar" },
        h("strong", {}, title),
        h("span", { className: "response-meta" }, "Ready"),
      ),
      h("pre", {}, "Run an endpoint to inspect its response."),
    );
  }

  return h("section", { className: "card response-panel" },
    h("div", { className: "response-toolbar" },
      h("strong", {}, title),
      h("div", { className: "response-meta" },
        h("span", {
          className: `status-code ${result.ok ? "" : "error"}`,
        }, String(result.status || "ERR")),
        h("span", {}, `${result.durationMs} ms`),
      ),
    ),
    h("pre", {}, formatPayload(result.data)),
  );
}

export function field(label, control, help) {
  return h("div", { className: "field" },
    h("label", { htmlFor: control.id }, label),
    control,
    help ? h("span", { className: "field-help" }, help) : null,
  );
}

export function methodBadge(method) {
  return h("span", {
    className: `method method-${method.toLowerCase()}`,
  }, method);
}
