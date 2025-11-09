# table-track/backend/c_interface.py
import os
from ctypes import CDLL, c_int, c_char_p, c_longlong
from config import Config

# Load C shared library
try:
    lib = CDLL(Config.CORE_LIB_PATH)
except OSError as e:
    raise RuntimeError(f"Failed to load C core library: {e}")

# Define C function signatures
lib.init_tabletrack_system.argtypes = []
lib.init_tabletrack_system.restype = None

lib.book_table.argtypes = [c_int, c_char_p, c_int, c_int]
lib.book_table.restype = c_int

lib.create_order.argtypes = [c_int, c_char_p]
lib.create_order.restype = c_int

lib.get_order_status.argtypes = [c_int]
lib.get_order_status.restype = c_int  # 0=confirmed, 1=preparing, 2=ready, 3=served

lib.update_order_status.argtypes = [c_int, c_int]
lib.update_order_status.restype = c_int  # 0=success, -1=fail

# Initialize C system on import
lib.init_tabletrack_system()

# Python wrappers
def book_table_c(hotel_id: int, time_slot: str, is_vip: int, user_id: int) -> int:
    return lib.book_table(hotel_id, time_slot.encode('utf-8'), is_vip, user_id)

def create_order_c(booking_id: int, items_json: str) -> int:
    return lib.create_order(booking_id, items_json.encode('utf-8'))

def get_order_status_c(order_id: int) -> int:
    return lib.get_order_status(order_id)

def update_order_status_c(order_id: int, status: int) -> bool:
    return lib.update_order_status(order_id, status) == 0