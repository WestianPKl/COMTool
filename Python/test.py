import socket

HOST = "127.0.0.1"
PORT = 5000

with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as server:

    server.bind((HOST, PORT))
    server.listen()

    print(f"Server listening on {HOST}:{PORT}")

    client, address = server.accept()

    with client:
        print(f"Connected: {address}")

        while True:
            data = client.recv(1024)

            if not data:
                break

            print(f"RX: {data}")

            client.sendall(data)

        print("Client disconnected")
