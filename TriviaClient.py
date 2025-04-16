import socket

SERVER_PORT = 1234
SERVER_IP = "127.0.0.1"
MAX_BTYES = 2048

def main():
    try:
        with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as clinet_sock:
            # Connecting to remote computer 1234
            server_address = (SERVER_IP, SERVER_PORT)
            clinet_sock.connect(server_address)

            #trying to recive the "Hello" msg from the Server
            server_msg = clinet_sock.recv(MAX_BTYES).decode()
            #Check if the msg is really hello, if true send "Hello" back
            if server_msg == "Hello":
                msg = "Hello"
                clinet_sock.sendall(msg.encode())    
            else:
                print(f"I got {server_msg} and not 'Hello'")
                
    except Exception as e:
        print(f"Couldn't connect to the server! - {e}")



if __name__ == "__main__":
    main()