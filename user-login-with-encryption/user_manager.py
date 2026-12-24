import mysql.connector
from password_handler import PasswordHasher
from datetime import datetime

class UserManager:
    def __init__(self):
        try:
            self.connection = mysql.connector.connect(
                host="localhost",
                user="root",
                password="password",
                database="user_credentials_db"
            )
            self.cursor = self.connection.cursor()
        except mysql.connector.Error as err:
            print(f"Connection Error: {err}")
            self.connection = None
            self.cursor = None
    
    def store_credentials(self, user_name: str, user_password: str) -> None:
        hashed_password, salt = PasswordHasher.pass_hashvalue(user_password)
        try:
            query = "INSERT INTO users (username, password, salt) VALUES (%s, %s, %s)"
            values = (user_name, hashed_password, salt.hex())
            self.cursor.execute(query, values)
            self.connection.commit()
            print(f"User '{user_name}' added successfully.")
        except mysql.connector.Error as err:
            print(f"Error: {err}")
            self.connection.rollback()

    def get_username(self, user_name: str):
        try:
            query = "SELECT username FROM users WHERE username = %s"    
            self.cursor.execute(query, (user_name,))                    
            return self.cursor.fetchone()                             
        except mysql.connector.Error as err:
            print(f"Error: {err}")
            return None
        
    def get_pass(self, user_name: str):
        try:
            query = "SELECT password, salt FROM users WHERE username = %s"
            self.cursor.execute(query, (user_name,))
            return self.cursor.fetchone()
        except mysql.connector.Error as err:
            print(f"Error: {err}")
            return None
    
    def update_last_login(self, user_name: str) -> None:
        try:
            query = "UPDATE users SET last_login = %s WHERE username = %s"
            now = datetime.now().strftime('%Y-%m-%d %H:%M:%S')
            self.cursor.execute(query, (now, user_name))
            self.connection.commit()
        except mysql.connector.Error as err:
            print(f"Error updating login time: {err}")

    def close(self) -> None:
        if self.connection and self.connection.is_connected():
            self.cursor.close()
            self.connection.close()