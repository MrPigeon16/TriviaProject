import socket
import json

SERVER_PORT = 1234
SERVER_IP = "127.0.0.1"
MAX_BYTES = 2048

LOGIN = json.dumps({"username": "user1", "password": "1234"})
SIGNUP = json.dumps({"username": "user1", "password": "1234", "mail": "user1@gmail.com"})

"""
Function creates a vaild msg format to send to server
"""
def messageCreator(msgKind: int, message):
    # zfill method for padding message length
    return str(msgKind) + str(len(message)).zfill(4) + message

def main():
    try:
        with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as client_sock:
            client_sock.connect((SERVER_IP, SERVER_PORT))

            # Sending hello to the serverv, Part - 1.0.1
            server_msg = client_sock.recv(MAX_BYTES).decode()
            if server_msg == "Hello":
                print("GOOD!, the server Send 'Hello'\n Sending back Hello to the server")
                client_sock.sendall("Hello".encode())
            else:
                print(f"I got {server_msg} and not 'Hello'\n")
                return # No point running the code no hello was recv from the server
            
            #Choosing what json to send to server, Part - 1.0.2
            whatToSend = int(input("Login - 1, Signup - 2: "))
            match whatToSend:
                case 1:
                    msgToServer = messageCreator(whatToSend, LOGIN)
                case 2:
                    msgToServer = messageCreator(whatToSend, SIGNUP)
                case _:
                    print("invalid option.")
                    return
            print(msgToServer)
            
            # Sending the Json format we created
            client_sock.sendall(msgToServer.encode()) 
            
            # Print and Recv server respond 
            server_msg = client_sock.recv(MAX_BYTES).decode() 
            print("Server:", server_msg)
            # Part 1.0.3 start

            

    except Exception as e:
        print(f"Couldn't connect to the server! - {e}")
    
    print("Client side: client saying bye bye")

if __name__ == "__main__":
    main()
