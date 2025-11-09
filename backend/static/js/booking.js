// booking.js
import { post } from "./api.js";
import { getCurrentUser } from "./auth.js";

export async function bookTable(hotelId, timeSlot) {
  const user = getCurrentUser();
  if (!user.id) throw new Error("User not logged in");

  // timeSlot must be "YYYY-MM-DD HH:MM"
  const payload = {
    user_id: user.id,
    hotel_id: hotelId,
    time_slot: timeSlot,
    is_vip: user.is_vip ? 1 : 0,
  };

  return await post("/api/book", payload);
}

// Helper: convert datetime-local to backend format
export function formatDateTimeLocal(inputValue) {
  // inputValue = "2025-11-10T19:30"
  const [date, time] = inputValue.split("T");
  return `${date} ${time}`;
}
