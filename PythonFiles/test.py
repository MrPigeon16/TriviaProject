import json
import socket
json = {'username': 'ilay', 'password': '2123'}

json.encode
"""
LOGIN = '{"username": "%s", "password": "%s"}'
filled = LOGIN  % ("ilay", "2123")
login_json = json.loads(filled)

print(login_json)  # {'username': 'ilay', 'password': '2123'}
"""