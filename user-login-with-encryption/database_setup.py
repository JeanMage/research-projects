import mysql.connector

def create_db_and_table():
    connection = mysql.connector.connect(
        host="localhost",
        user="root",
        password="password"
    )
        
    cursor = connection.cursor()
    cursor.execute("CREATE DATABASE IF NOT EXISTS user_credentials_db")
    connection.database = "user_credentials_db"

    create_table_query = """
    CREATE TABLE IF NOT EXISTS users (
        id INT AUTO_INCREMENT PRIMARY KEY,
        username VARCHAR(255) NOT NULL UNIQUE,
        password VARCHAR(255) NOT NULL,
        salt VARCHAR(255) NOT NULL,
        last_login DATETIME NULL
    );"""
    
    cursor.execute(create_table_query)
    connection.commit()
    cursor.close()
    connection.close()
    print("Database and table verified/created successfully.")
    
if __name__ == '__main__':
    create_db_and_table()
