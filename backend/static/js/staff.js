// staff/js/staff.js
const API_BASE = "http://localhost:5000";

// Reusable API functions for staff
export async function updateOrderStatus(orderId, status) {
  const response = await fetch(
    `${API_BASE}/api/staff/order/${orderId}/update`,
    {
      method: "PUT",
      headers: { "Content-Type": "application/json" },
      body: JSON.stringify({ status }),
    }
  );
  if (!response.ok) {
    const err = await response.json().catch(() => ({}));
    throw new Error(err.error || "Failed to update status");
  }
  return await response.json();
}

export async function uploadMenu(hotelId, file) {
  const formData = new FormData();
  formData.append("file", file);

  const response = await fetch(`${API_BASE}/api/hotel/${hotelId}/upload-menu`, {
    method: "POST",
    body: formData,
  });
  if (!response.ok) {
    throw new Error("Menu upload failed");
  }
  return await response.json();
}

// Optional: fetch active orders (if backend supports it)
export async function getActiveOrders() {
  const response = await fetch(`${API_BASE}/api/staff/orders`);
  if (!response.ok) throw new Error("Failed to load orders");
  return await response.json();
}