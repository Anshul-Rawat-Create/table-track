// order.js
import { post, get } from "./api.js";

export async function placeOrder(bookingId, items) {
  // items should be a JS array, e.g., [{item: "Biryani", qty: 2}]
  const payload = {
    booking_id: bookingId,
    items_json: JSON.stringify(items),
  };
  return await post("/api/order", payload);
}

export async function getOrderStatus(orderId) {
  return await get(`/api/order/${orderId}/status`);
}

// Poll status every N seconds (for live tracking like Domino's)
export function startOrderTracking(orderId, onStatusUpdate, intervalMs = 5000) {
  const interval = setInterval(async () => {
    try {
      const data = await getOrderStatus(orderId);
      onStatusUpdate(data.status);

      // Stop if served
      if (data.status === "served") {
        clearInterval(interval);
      }
    } catch (err) {
      console.error("Failed to fetch status:", err);
    }
  }, intervalMs);

  return () => clearInterval(interval); // return cleanup function
}