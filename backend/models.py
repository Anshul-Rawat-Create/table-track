# table-track/backend/models.py
import sqlite3
import os
from config import Config

def get_db():
    conn = sqlite3.connect(Config.DATABASE)
    conn.row_factory = sqlite3.Row  # Enables dict-like access
    return conn

def init_db():
    conn = get_db()
    # Users
    conn.execute('''
        CREATE TABLE IF NOT EXISTS users (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            name TEXT NOT NULL,
            email TEXT UNIQUE NOT NULL,
            password_hash TEXT NOT NULL,
            is_vip BOOLEAN DEFAULT 0
        )
    ''')
    # Hotels
    conn.execute('''
        CREATE TABLE IF NOT EXISTS hotels (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            name TEXT NOT NULL,
            email TEXT UNIQUE NOT NULL,
            password_hash TEXT NOT NULL,
            address TEXT,
            phone TEXT,
            open_time TEXT,
            close_time TEXT,
            menu_pdf TEXT,
            cover_photo TEXT,
            description TEXT
        )
    ''')
    # Bookings
    conn.execute('''
        CREATE TABLE IF NOT EXISTS bookings (
            id INTEGER PRIMARY KEY,
            user_id INTEGER,
            hotel_id INTEGER,
            time_slot TEXT,
            status TEXT DEFAULT 'active',
            FOREIGN KEY(user_id) REFERENCES users(id),
            FOREIGN KEY(hotel_id) REFERENCES hotels(id)
        )
    ''')
    # Orders
    conn.execute('''
        CREATE TABLE IF NOT EXISTS orders (
            id INTEGER PRIMARY KEY,
            booking_id INTEGER,
            items_json TEXT,
            status TEXT DEFAULT 'confirmed',
            total REAL,
            FOREIGN KEY(booking_id) REFERENCES bookings(id)
        )
    ''')
    conn.commit()
    conn.close()