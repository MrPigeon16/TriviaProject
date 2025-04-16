import socket

LISTEN_PORT = 1234
with socket.socket() as listening_sock:
            listening_sock.bind(('',LISTEN_PORT))
            listening_sock.listen(1)
            client_soc, client_address = listening_sock.accept()
            msg = "Hello"
            client_soc.sendall(msg.encode())    
            print("the server is running!")