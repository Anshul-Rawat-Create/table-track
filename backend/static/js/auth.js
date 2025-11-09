// auth.js
const API_BASE = "http://localhost:5000";

export async function login(email, password) {
  const response = await fetch(`${API_BASE}/api/login`, {
    method: "POST",
    headers: { "Content-Type": "application/json" },
    body: JSON.stringify({ email, password }),
  });
  if (!response.ok) throw new Error("Invalid credentials");
  const user = await response.json();

  // Save to localStorage
  localStorage.setItem("user_id", user.user_id);
  localStorage.setItem("user_name", user.name);
  localStorage.setItem("is_vip", user.is_vip);
  return user;
}

export async function signup(name, email, password) {
  const response = await fetch(`${API_BASE}/api/signup`, {
    method: "POST",
    headers: { "Content-Type": "application/json" },
    body: JSON.stringify({ name, email, password }),
  });
  if (!response.ok) {
    const err = await response.json();
    throw new Error(err.error || "Signup failed");
  }
  return await response.json();
}

export function isLoggedIn() {
  return !!localStorage.getItem("user_id");
}

export function getCurrentUser() {
  return {
    id: parseInt(localStorage.getItem("user_id")),
    name: localStorage.getItem("user_name"),
    is_vip: localStorage.getItem("is_vip") === "true",
  };
}

export function logout() {
  localStorage.clear();
}