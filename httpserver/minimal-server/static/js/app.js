import {
  createStore,
  field,
  h,
  methodBadge,
  mount,
  request,
  responseView,
  toast,
} from "./srishti-ui.js";

const app = document.querySelector("#app");
const statusPill = document.querySelector("#server-status");

const store = createStore({
  users: [],
  usersLoading: false,
  lastResponse: null,
  adminResponse: null,
  adminResponseKind: null,
  // Left blank deliberately: this file is served from the public document root, so a
  // pre-filled password would ship the credential to every visitor -- and would survive
  // in a copied example whose users.json has been changed. Type it in the admin page.
  credentials: { username: "admin", password: "" },
});

const endpoints = [
  { method: "GET", path: "/ping", label: "Health check", page: "overview" },
  { method: "GET", path: "/api/hello", label: "Greeting and user count", page: "playground" },
  { method: "POST", path: "/api/echo", label: "Echo a request body", page: "playground" },
  { method: "GET", path: "/api/error", label: "Intentional error response", page: "playground" },
  { method: "GET", path: "/api/users", label: "List users", page: "users" },
  { method: "GET", path: "/api/users/{id}", label: "Find a user", page: "users" },
  { method: "POST", path: "/api/users", label: "Create a user", page: "users" },
  { method: "PATCH", path: "/api/users/{id}", label: "Update a user", page: "users" },
  { method: "DELETE", path: "/api/users/{id}", label: "Delete a user", page: "users" },
  { method: "GET", path: "/metrics", label: "Protected server metrics", page: "admin" },
  { method: "GET", path: "/config", label: "Protected effective config", page: "admin" },
];

function pageShell(name, ...children) {
  return h("div", { className: "page", dataset: { page: name } }, children);
}

function pageHeading(eyebrow, title, description, action) {
  return h("div", { className: "page-heading" },
    h("div", {},
      h("p", { className: "eyebrow" }, eyebrow),
      h("h1", {}, title),
      description ? h("p", { className: "lede" }, description) : null,
    ),
    action,
  );
}

function endpointCard(endpoint) {
  return h("article", { className: "endpoint-card" },
    h("div", { className: "endpoint-topline" },
      methodBadge(endpoint.method),
      h("a", {
        className: "button button-secondary button-small",
        href: `#/${endpoint.page}`,
      }, "Open"),
    ),
    h("code", {}, endpoint.path),
    h("p", {}, endpoint.label),
  );
}

async function checkServer() {
  const result = await request("/ping");
  statusPill.className = `status-pill ${result.ok ? "status-online" : "status-offline"}`;
  statusPill.lastElementChild.textContent = result.ok ? "Server online" : "Server offline";
  return result;
}

async function refreshUsers({ quiet = false } = {}) {
  store.set({ usersLoading: true });
  if (currentRoute() === "users") renderRoute();
  const result = await request("/api/users");
  const users = result.ok && Array.isArray(result.data?.users) ? result.data.users : [];
  store.set({ users, usersLoading: false, lastResponse: result });
  if (!quiet && !result.ok) toast(`Unable to load users: ${result.statusText}`, "error");
  if (currentRoute() === "users") renderRoute();
  return result;
}

function overviewPage() {
  const state = store.get();
  return pageShell("overview",
    h("section", { className: "hero" },
      h("div", {},
        h("p", { className: "eyebrow" }, "Live service workspace"),
        h("h1", {}, "See the server. Exercise the API. Shape the data."),
        h("p", { className: "lede" },
          "A zero-dependency interface served by the same Srishti process. Browse every route, manage users, and inspect protected operational endpoints without leaving the browser.",
        ),
        h("div", { className: "hero-actions" },
          h("a", { className: "button button-primary", href: "#/users" }, "Manage users"),
          h("a", { className: "button button-secondary", href: "#/playground" }, "Open playground"),
        ),
      ),
      h("aside", { className: "hero-note" },
        h("span", { className: "eyebrow" }, "Architecture"),
        h("code", {}, "HTML + CSS + tiny DOM runtime"),
        h("p", {}, "No React, build step, CDN, or external dependency. Native ES modules call the same-origin REST API and render each view in place."),
      ),
    ),
    h("section", { className: "stats-grid", "aria-label": "Service summary" },
      h("article", { className: "stat-card" }, h("span", {}, "Endpoints"), h("strong", {}, String(endpoints.length))),
      h("article", { className: "stat-card" }, h("span", {}, "Users"), h("strong", {}, String(state.users.length))),
      h("article", { className: "stat-card" }, h("span", {}, "API style"), h("strong", {}, "REST")),
      h("article", { className: "stat-card" }, h("span", {}, "Dependencies"), h("strong", {}, "Zero")),
    ),
    h("div", { className: "section-heading" },
      h("div", {}, h("h2", {}, "Endpoint directory"), h("p", {}, "Every service currently exposed by this application.")),
    ),
    h("section", { className: "endpoint-grid" }, endpoints.map(endpointCard)),
  );
}

function userTable(state) {
  if (state.usersLoading) {
    return h("div", { className: "loading-state" }, "Loading users…");
  }
  if (!state.users.length) {
    return h("div", { className: "empty-state" }, "No users returned by the service.");
  }

  return h("div", { className: "table-wrap" },
    h("table", {},
      h("thead", {}, h("tr", {},
        h("th", {}, "ID"),
        h("th", {}, "Name"),
        h("th", {}, "Role"),
        h("th", {}, "Actions"),
      )),
      h("tbody", {}, state.users.map((user) =>
        h("tr", {},
          h("td", {}, user.id),
          h("td", {}, user.name),
          h("td", {}, h("span", { className: "role-badge" }, user.role)),
          h("td", {},
            h("div", { className: "row-actions" },
              h("button", {
                className: "button button-secondary button-small",
                type: "button",
                onClick: () => populateEditForm(user),
              }, "Edit"),
              h("button", {
                className: "button button-danger button-small",
                type: "button",
                onClick: () => deleteUser(user),
              }, "Delete"),
            ),
          ),
        ),
      )),
    ),
  );
}

function populateEditForm(user) {
  const form = document.querySelector("#user-form");
  form.elements.id.value = user.id;
  form.elements.name.value = user.name;
  form.elements.role.value = user.role;
  form.querySelector("[data-form-title]").textContent = `Edit user #${user.id}`;
  form.querySelector("[data-submit-label]").textContent = "Update user";
  form.querySelector("[data-cancel-edit]").hidden = false;
  form.scrollIntoView({ behavior: "smooth", block: "center" });
}

function resetUserForm(form) {
  form.reset();
  form.elements.id.value = "";
  form.querySelector("[data-form-title]").textContent = "Create a user";
  form.querySelector("[data-submit-label]").textContent = "Create user";
  form.querySelector("[data-cancel-edit]").hidden = true;
}

async function submitUser(event) {
  event.preventDefault();
  const form = event.currentTarget;
  const data = new FormData(form);
  const id = data.get("id");
  const body = {
    name: String(data.get("name") ?? "").trim(),
    role: String(data.get("role") ?? "").trim(),
  };

  if (!body.name || !body.role) {
    toast("Name and role are required.", "error");
    return;
  }

  const result = await request(id ? `/api/users/${id}` : "/api/users", {
    method: id ? "PATCH" : "POST",
    body,
  });
  store.set({ lastResponse: result });

  if (result.ok) {
    toast(id ? `User #${id} updated.` : "User created.");
    resetUserForm(form);
    await refreshUsers({ quiet: true });
  } else {
    toast(`Request failed with status ${result.status}.`, "error");
    renderRoute();
  }
}

async function deleteUser(user) {
  if (!window.confirm(`Delete ${user.name} (#${user.id})?`)) return;
  const result = await request(`/api/users/${user.id}`, { method: "DELETE" });
  store.set({ lastResponse: result });
  if (result.ok) {
    toast(`Deleted ${user.name}.`);
    await refreshUsers({ quiet: true });
  } else {
    toast(`Delete failed with status ${result.status}.`, "error");
    renderRoute();
  }
}

async function findUser(event) {
  event.preventDefault();
  const id = new FormData(event.currentTarget).get("id");
  const result = await request(`/api/users/${id}`);
  store.set({ lastResponse: result });
  renderRoute();
}

function usersPage() {
  const state = store.get();
  const idInput = h("input", { id: "find-user-id", name: "id", type: "number", min: "1", value: "1", required: true });
  const nameInput = h("input", { id: "user-name", name: "name", type: "text", placeholder: "Ada Lovelace", autocomplete: "off", required: true });
  const roleInput = h("input", { id: "user-role", name: "role", type: "text", placeholder: "editor", autocomplete: "off", required: true });

  return pageShell("users",
    pageHeading(
      "Data workspace",
      "Users",
      "Create, inspect, update, and remove records through the annotated REST controller.",
      h("button", { className: "button button-secondary", type: "button", onClick: () => refreshUsers() }, "Refresh users"),
    ),
    h("section", { className: "split-grid" },
      h("div", { className: "form-grid" },
        h("form", { id: "user-form", className: "card form-grid", onSubmit: submitUser },
          h("input", { name: "id", type: "hidden", value: "" }),
          h("div", {}, h("p", { className: "eyebrow" }, "Write operation"), h("h2", { dataset: { formTitle: "" } }, "Create a user")),
          field("Name", nameInput),
          field("Role", roleInput, "Examples: reader, editor, maintainer"),
          h("div", { className: "form-actions" },
            h("button", { className: "button button-primary", type: "submit" },
              h("span", { dataset: { submitLabel: "" } }, "Create user"),
            ),
            h("button", {
              className: "button button-secondary",
              type: "button",
              hidden: true,
              dataset: { cancelEdit: "" },
              onClick: (event) => resetUserForm(event.currentTarget.form),
            }, "Cancel"),
          ),
        ),
        h("form", { className: "card", onSubmit: findUser },
          h("h3", {}, "Find by ID"),
          h("div", { className: "inline-form field" },
            idInput,
            h("button", { className: "button button-secondary", type: "submit" }, "Find"),
          ),
        ),
      ),
      h("div", { className: "form-grid" },
        h("section", { className: "card" },
          h("div", { className: "toolbar" },
            h("div", {}, h("h2", {}, "Current users"), h("span", { className: "field-help" }, `${state.users.length} records`)),
          ),
          userTable(state),
        ),
        responseView(state.lastResponse, "Latest users response"),
      ),
    ),
  );
}

async function runPlayground(method, path, body, contentType) {
  const result = await request(path, {
    method,
    body,
    headers: contentType ? { "content-type": contentType } : {},
  });
  store.set({ lastResponse: result });
  renderRoute();
}

function playgroundPage() {
  const state = store.get();
  const echoInput = h("textarea", {
    id: "echo-body",
    placeholder: "Type any text to echo…",
    value: "Hello from the browser",
  });

  return pageShell("playground",
    pageHeading(
      "Request laboratory",
      "API playground",
      "Run the utility endpoints and inspect raw status codes, timing, and response bodies.",
    ),
    h("section", { className: "split-grid" },
      h("div", { className: "form-grid" },
        h("section", { className: "card" },
          h("h2", {}, "Quick requests"),
          h("div", { className: "playground-list" },
            playgroundAction("GET", "/ping", "Server health", () => runPlayground("GET", "/ping")),
            playgroundAction("GET", "/api/hello", "Greeting + user count", () => runPlayground("GET", "/api/hello")),
            playgroundAction("GET", "/api/error", "Expected HTTP 500", () => runPlayground("GET", "/api/error")),
          ),
        ),
        h("section", { className: "card form-grid" },
          h("div", {}, h("p", { className: "eyebrow" }, "POST request"), h("h2", {}, "Echo body")),
          field("Request body", echoInput, "Sent as UTF-8 text and returned inside a JSON envelope."),
          h("button", {
            className: "button button-primary",
            type: "button",
            onClick: () => runPlayground("POST", "/api/echo", echoInput.value, "text/plain;charset=UTF-8"),
          }, "Send echo request"),
        ),
      ),
      responseView(state.lastResponse, "Playground response"),
    ),
  );
}

function playgroundAction(method, path, description, onClick) {
  return h("div", { className: "playground-action" },
    methodBadge(method),
    h("div", {}, h("strong", {}, path), h("small", {}, description)),
    h("button", { className: "button button-secondary button-small", type: "button", onClick }, "Run"),
  );
}

async function runAdmin(path, kind) {
  const result = await request(path, { auth: store.get().credentials });
  store.set({ adminResponse: result, adminResponseKind: kind });
  renderRoute();
}

function formatBytes(value) {
  if (!Number.isFinite(value)) return "—";
  const units = ["B", "KB", "MB", "GB", "TB"];
  let amount = value;
  let unit = 0;
  while (amount >= 1024 && unit < units.length - 1) {
    amount /= 1024;
    unit += 1;
  }
  return `${amount >= 10 || unit === 0 ? amount.toFixed(0) : amount.toFixed(1)} ${units[unit]}`;
}

function formatSeconds(value) {
  if (!Number.isFinite(value)) return "—";
  if (value < 60) return `${Math.round(value)} sec`;
  if (value < 3600) return `${Math.floor(value / 60)}m ${Math.round(value % 60)}s`;
  return `${Math.floor(value / 3600)}h ${Math.floor((value % 3600) / 60)}m`;
}

function metricGroup(title, entries) {
  return h("article", { className: "metric-group" },
    h("h3", {}, title),
    h("dl", { className: "metric-list" }, entries.map(([label, value]) =>
      h("div", { className: "metric-row" },
        h("dt", {}, label),
        h("dd", {}, value ?? "—"),
      ),
    )),
  );
}

function metricsDashboard(result) {
  const metrics = result?.data;
  if (!result?.ok || !metrics || typeof metrics !== "object" || !metrics.http) {
    return null;
  }

  const connections = metrics.http.connections ?? {};
  const requests = metrics.http.requests ?? {};
  const process = metrics.process ?? {};
  const system = metrics.system ?? {};
  const responses = metrics.http.responses ?? {};

  return h("section", { className: "metrics-dashboard" },
    h("div", { className: "metrics-heading" },
      h("div", {},
        h("p", { className: "eyebrow" }, "JSON metrics"),
        h("h2", {}, "Live server snapshot"),
      ),
      h("span", { className: "role-badge" }, `${result.durationMs} ms fetch`),
    ),
    h("div", { className: "metrics-summary" },
      h("article", { className: "metric-highlight" }, h("span", {}, "Active requests"), h("strong", {}, String(requests.active ?? 0))),
      h("article", { className: "metric-highlight" }, h("span", {}, "Completed"), h("strong", {}, String(requests.completed ?? 0))),
      h("article", { className: "metric-highlight" }, h("span", {}, "Average latency"), h("strong", {}, `${requests.durationAverageMillis ?? 0} ms`)),
      h("article", { className: "metric-highlight" }, h("span", {}, "Uptime"), h("strong", {}, formatSeconds(process.uptimeSeconds))),
    ),
    h("div", { className: "metric-group-grid" },
      metricGroup("Connections", [
        ["Accepted", connections.accepted],
        ["Active", connections.active],
        ["Peak active", connections.maxActive],
        ["Closed", connections.closed],
      ]),
      metricGroup("Responses", Object.entries(responses).map(([status, count]) => [`HTTP ${status}`, count])),
      metricGroup("Process", [
        ["CPU time", `${process.cpuSeconds ?? 0} sec`],
        ["Resident memory", formatBytes(process.memoryResidentBytes)],
        ["Virtual memory", formatBytes(process.memoryVirtualBytes)],
        ["Threads", process.threads],
      ]),
      metricGroup("System", [
        ["Logical CPUs", system.cpuCount],
        ["Total memory", formatBytes(system.memoryTotalBytes)],
        ["Available memory", formatBytes(system.memoryAvailableBytes)],
        ["Response bytes", formatBytes(metrics.http.responseBody?.bytesTotal)],
      ]),
    ),
  );
}

function adminPage() {
  const state = store.get();
  const username = h("input", {
    id: "admin-username",
    type: "text",
    value: state.credentials.username,
    autocomplete: "username",
    onInput: (event) => store.set({ credentials: { ...store.get().credentials, username: event.target.value } }),
  });
  const password = h("input", {
    id: "admin-password",
    type: "password",
    value: state.credentials.password,
    autocomplete: "current-password",
    onInput: (event) => store.set({ credentials: { ...store.get().credentials, password: event.target.value } }),
  });

  return pageShell("admin",
    pageHeading(
      "Operations",
      "Admin endpoints",
      "Inspect metrics and effective configuration through file-backed Basic authentication.",
    ),
    h("section", { className: "admin-grid" },
      h("section", { className: "card form-grid" },
        h("div", {}, h("p", { className: "eyebrow" }, "Authentication"), h("h2", {}, "Admin access")),
        h("p", { className: "credential-note" },
          "Credentials stay in memory for this browser tab and are sent only to this same-origin server.",
        ),
        field("Username", username),
        field("Password", password),
        h("div", { className: "form-actions" },
          h("button", {
            className: "button button-primary",
            type: "button",
            onClick: () => runAdmin("/metrics?format=json", "metrics-json"),
          }, "Metrics dashboard"),
          h("button", {
            className: "button button-secondary",
            type: "button",
            onClick: () => runAdmin("/metrics?format=prometheus", "metrics-prometheus"),
          }, "Prometheus text"),
          h("button", {
            className: "button button-secondary",
            type: "button",
            onClick: () => runAdmin("/config", "config"),
          }, "Load config"),
        ),
      ),
      h("div", { className: "form-grid" },
        state.adminResponseKind === "metrics-json"
          ? metricsDashboard(state.adminResponse)
          : null,
        responseView(state.adminResponse, "Protected response"),
      ),
    ),
  );
}

function notFoundPage() {
  return pageShell("not-found",
    pageHeading("404", "That view does not exist.", "Choose a workspace from the navigation."),
    h("a", { className: "button button-primary", href: "#/overview" }, "Return to overview"),
  );
}

const pages = {
  overview: overviewPage,
  users: usersPage,
  playground: playgroundPage,
  admin: adminPage,
};

function currentRoute() {
  return location.hash.replace(/^#\/?/, "").split("/")[0] || "overview";
}

function renderRoute() {
  const route = currentRoute();
  const render = pages[route] ?? notFoundPage;
  document.querySelectorAll("[data-nav]").forEach((link) => {
    link.classList.toggle("active", link.dataset.nav === route);
  });
  mount(app, render());
  document.title = `${route === "overview" ? "Srishti Service Console" : `${route[0].toUpperCase()}${route.slice(1)} · Srishti`}`;
}

window.addEventListener("hashchange", renderRoute);
window.addEventListener("DOMContentLoaded", async () => {
  renderRoute();
  await Promise.all([checkServer(), refreshUsers({ quiet: true })]);
  renderRoute();
});
