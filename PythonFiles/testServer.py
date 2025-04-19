import socket

LISTEN_PORT = 1234
MAX_BYTES = 2048

with socket.socket() as listening_sock:
            listening_sock.bind(('',LISTEN_PORT))
            listening_sock.listen(1)
            client_soc, client_address = listening_sock.accept()
            msg = "Hello"
            client_soc.sendall(msg.encode())    
            print("the server is running!")
            #recv the hello msg from the client
            client_msg = client_soc.recv(MAX_BYTES).decode()
            print(client_msg)
            
            #recv the json from the client
            client_msg = client_soc.recv(MAX_BYTES).decode()
            print(client_msg)
            msg = f"This is the message I recived from you\n{client_msg}"
            client_soc.sendall(msg.encode())   
            print("Server Side:Server saying bye bye")
