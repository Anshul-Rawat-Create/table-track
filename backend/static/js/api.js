// api.js
const API_BASE = "http://localhost:5000";

async function apiGet(endpoint) {
  const resp = await fetch(API_BASE + endpoint);
  return resp.json();
}

async function apiPost(endpoint, data) {
  const resp = await fetch(API_BASE + endpoint, {
    method: "POST",
    headers: { "Content-Type": "application/json" },
    body: JSON.stringify(data),
  });
  return resp.json();
}

function logout() {
  localStorage.clear();
  window.location.href = "../index.html";
}