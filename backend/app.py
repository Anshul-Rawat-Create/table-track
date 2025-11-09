# table-track/backend/app.py
from flask import Flask, render_template
from config import Config
from models import init_db
import os

# Ensure upload and database folders exist
os.makedirs(os.path.join(Config.UPLOAD_FOLDER, 'hotels'), exist_ok=True)
os.makedirs(os.path.dirname(Config.DATABASE), exist_ok=True)

app = Flask(__name__)
app.config.from_object(Config)

# Initialize database
init_db()

# Register blueprints
from routes.auth import auth_bp
from routes.customer import customer_bp
from routes.staff import staff_bp
from routes.hotel_mgmt import hotel_bp

app.register_blueprint(auth_bp)
app.register_blueprint(customer_bp)
app.register_blueprint(staff_bp)
app.register_blueprint(hotel_bp)

# === Frontend Routes ===
@app.route('/')
def home():
    return render_template('index.html')

@app.route('/login')
def login_page():
    return render_template('login.html')

@app.route('/signup')
def signup_page():
    return render_template('signup.html')

# Customer
@app.route('/customer/dashboard')
def customer_dashboard():
    return render_template('customer/dashboard.html')

@app.route('/customer/book-table')
def book_table_page():
    return render_template('customer/book-table.html')

@app.route('/customer/order-food')
def order_food_page():
    return render_template('customer/order-food.html')

@app.route('/customer/view-menu')
def view_menu_page():
    return render_template('customer/view-menu.html')

# Staff
@app.route('/staff/dashboard')
def staff_dashboard():
    return render_template('staff/dashboard.html')

@app.route('/staff/upload-menu')
def staff_upload_menu():
    return render_template('staff/upload-menu.html')

# Public
@app.route('/public/hotel')
def hotel_page():
    return render_template('public/hotel.html')

# Hotel Owner
@app.route('/owner/register')
def register_hotel_page():
    return render_template('owner/register-hotel.html')

if __name__ == '__main__':
    app.run(debug=True, host='0.0.0.0', port=5000)