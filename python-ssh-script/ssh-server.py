import socket
import paramiko
import threading
import sys

host_key = paramiko.RSAKey(filename='test_rsa.key')

class Server (paramiko.ServerInterface):
    def __init__(self, allowed_user, allowed_pass):
        self.event = threading.Event()
        self.allowed_user = allowed_user
        self.allowed_pass = allowed_pass
 
    def check_channel_request(self, kind, chanid):
        if kind == 'session':
            return paramiko.OPEN_SUCCEEDED
        return paramiko.OPEN_FAILED_ADMINISTRATIVELY_PROHIBITED
 
    def check_auth_password(self, username, password):
        if (username == self.allowed_user) and (password == self.allowed_pass):
            return paramiko.AUTH_SUCCESSFUL
        return paramiko.AUTH_FAILED

if __name__ == '__main__':
    server_ip = input("Enter Bind IP (e.g., 0.0.0.0): ")
    ssh_port = int(input("Enter Port to listen on (e.g., 2222): "))
    allowed_username = input("Set Allowed Username: ")
    allowed_password = input("Set Allowed Password: ")

    try:
        sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        sock.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
        sock.bind((server_ip, ssh_port))
        sock.listen(100)
        print('[+] Listening for connection ...')
        client, addr = sock.accept()
    except Exception as e:
        print('[-] Listen failed: ' + str(e))
        sys.exit(1)
    print('[+] Got a connection!')

    try:
        bhSession = paramiko.Transport(client)
        bhSession.add_server_key(host_key)
        server = Server(allowed_username, allowed_password)
        try:
            bhSession.start_server(server=server)
        except paramiko.SSHException as x:
            print('[-] SSH negotiation failed.')
        
        chan = bhSession.accept(20)
        if chan is None:
            print('[-] No channel opened.')
            sys.exit(1)
            
        print('[+] Authenticated!')
        chan.send('Welcome to bh_ssh')
        
        while True:
            command = input("Enter command: ").strip()
            if not command:
                continue
            if command != 'exit':
                chan.send(command)
                print(chan.recv(4096).decode('utf-8') + '\n')
            else:
                chan.send('exit')
                print('Exiting...')
                break

            
            import subprocess
            try:
                output = subprocess.check_output(command, shell=True, stderr=subprocess.STDOUT)
                chan.send(output)
            except Exception as e:
                chan.send(str(e).encode('utf-8'))
                
        bhSession.close()

    except Exception as e:
        print('[-] Caught exception: ' + str(e))
        try:
            bhSession.close()
        except:
            pass
        sys.exit(1)