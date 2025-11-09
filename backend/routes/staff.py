# table-track/backend/routes/staff.py
from flask import Blueprint, request, jsonify
from c_interface import update_order_status_c

staff_bp = Blueprint('staff', __name__)

@staff_bp.route('/api/staff/order/<int:order_id>/update', methods=['PUT'])
def update_order(order_id):
    data = request.get_json()
    if not data or 'status' not in data:
        return jsonify({"error": "Missing 'status' field"}), 400

    status_str = data['status']
    status_map = {"confirmed": 0, "preparing": 1, "ready": 2, "served": 3}

    if status_str not in status_map:
        return jsonify({"error": "Invalid status"}), 400

    success = update_order_status_c(order_id, status_map[status_str])
    if not success:
        return jsonify({"error": "Order not found"}), 404

    return jsonify({"msg": "Status updated"})