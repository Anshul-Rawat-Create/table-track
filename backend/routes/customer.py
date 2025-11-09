# table-track/backend/routes/customer.py
from flask import Blueprint, request, jsonify
from models import get_db
from c_interface import book_table_c, create_order_c, get_order_status_c

customer_bp = Blueprint('customer', __name__)

@customer_bp.route('/api/book', methods=['POST'])
def book_table():
    data = request.json
    booking_id = book_table_c(
        hotel_id=data['hotel_id'],
        time_slot=data['time_slot'],      # "2025-11-10 19:30"
        is_vip=int(data['is_vip']),
        user_id=data['user_id']
    )
    if booking_id < 0:
        return jsonify({"error": "Slot not available"}), 400

    db = get_db()
    db.execute(
        'INSERT INTO bookings (id, user_id, hotel_id, time_slot) VALUES (?, ?, ?, ?)',
        (booking_id, data['user_id'], data['hotel_id'], data['time_slot'])
    )
    db.commit()
    return jsonify({"booking_id": booking_id})

@customer_bp.route('/api/order', methods=['POST'])
def place_order():
    data = request.json
    order_id = create_order_c(data['booking_id'], data['items_json'])
    if order_id < 0:
        return jsonify({"error": "Failed to create order"}), 400

    db = get_db()
    db.execute(
        'INSERT INTO orders (id, booking_id, items_json) VALUES (?, ?, ?)',
        (order_id, data['booking_id'], data['items_json'])
    )
    db.commit()
    return jsonify({"order_id": order_id})

@customer_bp.route('/api/order/<int:order_id>/status')
def order_status(order_id):
    status_code = get_order_status_c(order_id)
    status_map = {0: "confirmed", 1: "preparing", 2: "ready", 3: "served"}
    return jsonify({"status": status_map.get(status_code, "unknown")})