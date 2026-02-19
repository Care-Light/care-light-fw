import requests

if __name__ == '__main__':
    # 192.168.4.1
    response = requests.get("http://192.168.4.1/ping")
    print(response.status_code)
    print(response.text)