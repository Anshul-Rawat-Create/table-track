# table-track/backend/routes/hotel_mgmt.py
from flask import Blueprint, request, jsonify, current_app
from models import get_db
import os
import hashlib

hotel_bp = Blueprint('hotel', __name__)

@hotel_bp.route('/api/hotel/register', methods=['POST'])
def register_hotel():
    data = request.json
    db = get_db()
    try:
        cur = db.execute(
            '''INSERT INTO hotels (name, email, password_hash, address, phone, open_time, close_time, description, cover_photo)
               VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?)''',
            (data['name'], data['email'], hashlib.sha256(data['password'].encode()).hexdigest(),
             data.get('address'), data.get('phone'), data.get('open_time'), data.get('close_time'),
             data.get('description'), data.get('cover_photo'))
        )
        hotel_id = cur.lastrowid
        db.commit()
        return jsonify({"hotel_id": hotel_id}), 201
    except Exception as e:
        return jsonify({"error": str(e)}), 400

@hotel_bp.route('/api/hotel/<int:hotel_id>/upload-menu', methods=['POST'])
def upload_menu(hotel_id):
    if 'file' not in request.files:
        return jsonify({"error": "No file"}), 400
    file = request.files['file']
    if file.filename.endswith('.pdf'):
        filename = f"menu_{hotel_id}.pdf"
        path = os.path.join(current_app.config['UPLOAD_FOLDER'], 'hotels', str(hotel_id))
        os.makedirs(path, exist_ok=True)
        file.save(os.path.join(path, filename))

        db = get_db()
        db.execute('UPDATE hotels SET menu_pdf = ? WHERE id = ?', (filename, hotel_id))
        db.commit()
        return jsonify({"msg": "Menu uploaded"})
    return jsonify({"error": "Only PDF allowed"}), 400

@hotel_bp.route('/api/hotel/<int:hotel_id>', methods=['GET'])
def get_hotel(hotel_id):
    db = get_db()
    hotel = db.execute(
        '''SELECT id, name, address, phone, open_time, close_time,
                  description, cover_photo, menu_pdf
           FROM hotels WHERE id = ?''',
        (hotel_id,)
    ).fetchone()

    if hotel is None:
        return jsonify({"error": "Hotel not found"}), 404

    return jsonify({
        "id": hotel["id"],
        "name": hotel["name"],
        "address": hotel["address"],
        "phone": hotel["phone"],
        "open_time": hotel["open_time"],
        "close_time": hotel["close_time"],
        "description": hotel["description"] or "Welcome to our restaurant!",
        "cover_photo": hotel["cover_photo"],
        "menu_pdf": hotel["menu_pdf"]
    })


@hotel_bp.route('/api/hotel/<int:hotel_id>/upload-cover', methods=['POST'])
def upload_cover_photo(hotel_id):
    if 'file' not in request.files:
        return jsonify({"error": "No file"}), 400
    file = request.files['file']
    if file.filename.lower().endswith(('.png', '.jpg', '.jpeg')):
        # Generate safe filename
        ext = os.path.splitext(file.filename)[1]
        filename = f"cover_{hotel_id}{ext}"
        path = os.path.join(current_app.config['UPLOAD_FOLDER'], 'hotels', str(hotel_id))
        os.makedirs(path, exist_ok=True)
        file.save(os.path.join(path, filename))

        db = get_db()
        db.execute('UPDATE hotels SET cover_photo = ? WHERE id = ?', (filename, hotel_id))
        db.commit()
        return jsonify({"msg": "Cover photo uploaded"})
    return jsonify({"error": "Only PNG/JPG allowed"}), 400