from flask import Flask, render_template, request, redirect, url_for, session
from password_handler import PasswordValidator, PasswordHasher
from user_manager import UserManager

app = Flask(__name__)
app.secret_key = 'add_a_super_secret_session_key'

@app.route('/', methods=['GET', 'POST'])
def login():
    index_page_message = ""

    if request.method == "GET":
        if 'username' in session:
            return render_template("dashboard.html", username=session['username'])
        return render_template("index.html", index_page_message=index_page_message)
    
    if request.method == 'POST':
        username = request.form.get("username", "").strip()
        password = request.form.get("password", "")
        action = request.form.get("action", "")
        
        if not username or not password:
            return render_template("index.html", index_page_message="Please fill in all fields.")

        user_manager = UserManager()
            
        if action == "login":
            user_data = user_manager.get_username(username)
            if user_data:
                stored_password, stored_salt = user_manager.get_pass(username)
                stored_salt_byte = bytes.fromhex(stored_salt)
                
                hashed_input_password, _ = PasswordHasher.hash_with_salt(password, stored_salt_byte)
                
                if hashed_input_password == stored_password:
                    user_manager.update_last_login(username)
                    session['username'] = username
                    user_manager.close()
                    return render_template("dashboard.html", username=username)
                else: 
                    index_page_message = "Incorrect Password."
            else: 
                index_page_message = "Username does not exist. Please register."
    
        elif action == "register":
            user_data = user_manager.get_username(username)
            if user_data: 
                index_page_message = "Username already exists."
            else:
                validate_password = PasswordValidator(password)
                if validate_password.is_valid():
                    user_manager.store_credentials(username, password)
                    index_page_message = "User registered successfully. You can now login."
                else: 
                    index_page_message = "Weak password! Needs 8+ chars, 1 uppercase, 1 number, 1 special char."   
    
        user_manager.close()
    return render_template("index.html", index_page_message=index_page_message)

@app.route('/logout')
def logout():
    session.pop('username', None)
    return redirect(url_for('login'))

if __name__ == '__main__':
    app.run(debug=True)
