import string
import hashlib
import os

class PasswordValidator:
    def __init__(self, user_password: str) -> None:
        self.user_password = user_password

    def check_length(self) -> bool:
        return len(self.user_password) >= 8

    def check_upper(self) -> bool:
        return any(i.isupper() for i in self.user_password)

    def check_digit(self) -> bool:
        return any(i.isdigit() for i in self.user_password)

    def check_special_char(self) -> bool:
        return any(i in string.punctuation for i in self.user_password)

    def is_valid(self) -> bool:
        return self.check_length() and self.check_upper() and self.check_digit() and self.check_special_char()


class PasswordHasher:
    @staticmethod
    def pass_hashvalue(user_password: str) -> tuple:
        salt = os.urandom(16)
        hashed = hashlib.pbkdf2_hmac('sha256', user_password.encode('utf-8'), salt, 600000)
        return hashed.hex(), salt
    
    @staticmethod                               
    def hash_with_salt(user_password: str, salt: bytes) -> tuple:
        hashed = hashlib.pbkdf2_hmac('sha256', user_password.encode('utf-8'), salt, 600000)
        return hashed.hex(), salt

