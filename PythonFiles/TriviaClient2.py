import socket
import json

LOGIN_CODE = 1
SIGNUP_CODE = 2

SERVER_PORT = 1234
SERVER_IP = "127.0.0.1"
MAX_BYTES = 2048
LOGIN = '{"username": "%s", "password": "%s"}'
SIGNUP = '{"username": "%s", "password": "%s", "mail": "%s"}'

"""
Function creates a vaild msg format to send to server
"""
def messageCreator(msgKind: int, message: str) -> bytes:
    length = len(message)
    return msgKind.to_bytes(1, "big") + length.to_bytes(4, "little") + message.encode()


def sendMsgAndPrintServerRespond(functionSocket: socket ,clientMsg):
    print(f"Client sending: {clientMsg}")
    functionSocket.sendall(clientMsg) 

    server_msg = functionSocket.recv(MAX_BYTES).decode() 
    print("Server:", server_msg)

#This part is for 1.0.3
#This python scirpt do all the checking we need
def main():
    try:
        with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as client_sock:
            client_sock.connect((SERVER_IP, SERVER_PORT))
            '''
            print("Please work")
            createMsg = SIGNUP % ("PIGEON", "1234","Pigeon@gmail.com") 
            #singup_json = json.loads(createMsg)
            sendMsgAndPrintServerRespond(client_sock, messageCreator(SIGNUP_CODE,createMsg))
            
            # Client have to be signed in the login 

            print("Client have to be signed in the login ")
            createMsg = LOGIN % ("iceCube", "5000") 
            #login_json = json.loads(createMsg)
            sendMsgAndPrintServerRespond(client_sock, messageCreator(LOGIN_CODE,createMsg))

            
            # Client can't signup with the same username twice
            
            print("Client can't signup with the same username twice")
            createMsg = SIGNUP % ("PIGEON", "1234","Pigeon@gmail.com") 
            #singup_json = json.loads(createMsg)
            sendMsgAndPrintServerRespond(client_sock, messageCreator(SIGNUP_CODE,createMsg))


            # Client can't be connected if he alreay connected

            print("Client can't be connected if he alreay connected")
            createMsg = LOGIN % ("yona", "2333") 
            #login_json = json.loads(createMsg)
            sendMsgAndPrintServerRespond(messageCreator(client_sock, LOGIN_CODE,createMsg))
            sendMsgAndPrintServerRespond(messageCreator(client_sock, LOGIN_CODE,createMsg))
            
            # Input check on usernames <- no idea what to do in here

            #:)            
            '''
            #You can comment this, if you don't want to while loop and just run what's above
            while True:
                username = input("Enter your username: ")
                password = input("Enter your password: ")
                whatToSend = int(input("Login - 1, Signup - 2: "))
                match whatToSend:
                    case 1:
                        createMsg = LOGIN % (username, password) 
                        #login_json = json.loads(createMsg)
                        sendMsgAndPrintServerRespond(client_sock, messageCreator(LOGIN_CODE,createMsg)) 
                    case 2:
                        email = input("Enter your email: ")
                        createMsg = SIGNUP % (username, password, email)
                        #signup_json = json.loads(createMsg)
                        sendMsgAndPrintServerRespond(client_sock, messageCreator(SIGNUP_CODE, createMsg))

                    case _:
                        print("invalid option. BYE BYE")
                        break
                    

    except Exception as e:
        print(f"Couldn't connect to the server! - {e}")
    
    print("Client side: client saying bye bye")

if __name__ == "__main__":
    main()


