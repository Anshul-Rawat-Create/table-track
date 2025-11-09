# table-track/backend/config.py
import os

class Config:
    SECRET_KEY = os.environ.get('SECRET_KEY', 'tabletrack-dev-key')
    # Paths relative to backend/
    UPLOAD_FOLDER = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'uploads')
    DATABASE = os.path.join(os.path.dirname(__file__), '..', 'database', 'tabletrack.db')
    CORE_LIB_PATH = os.path.join(os.path.dirname(__file__), '..', 'core_c', 'lib', 'libtabletrack.so')