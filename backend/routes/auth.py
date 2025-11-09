# table-track/backend/routes/auth.py
from flask import Blueprint, request, jsonify
from models import get_db
import hashlib
import sqlite3

auth_bp = Blueprint('auth', __name__)

def hash_password(pw):
    return hashlib.sha256(pw.encode()).hexdigest()

@auth_bp.route('/api/signup', methods=['POST'])
def signup():
    data = request.json
    db = get_db()
    try:
        db.execute(
            'INSERT INTO users (name, email, password_hash) VALUES (?, ?, ?)',
            (data['name'], data['email'], hash_password(data['password']))
        )
        db.commit()
        return jsonify({"msg": "User created"}), 201
    except sqlite3.IntegrityError:
        return jsonify({"error": "Email already exists"}), 400

@auth_bp.route('/api/login', methods=['POST'])
def login():
    data = request.json
    db = get_db()
    user = db.execute(
        'SELECT id, name, is_vip FROM users WHERE email = ? AND password_hash = ?',
        (data['email'], hash_password(data['password']))
    ).fetchone()

    if user:
        return jsonify({
            "user_id": user['id'],
            "name": user['name'],
            "is_vip": bool(user['is_vip'])
        })
    return jsonify({"error": "Invalid credentials"}), 401