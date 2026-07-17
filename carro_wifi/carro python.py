import tkinter as tk
import requests

ESP_IP = "192.168.15.4"

#functions button 1
def button1_press(event):
    requests.get(f"http://{ESP_IP}/forward")

def button1_release(event):
    requests.get(f"http://{ESP_IP}/stop")

#functions button 2
def button2_press(event):
    requests.get(f"http://{ESP_IP}/left")

def button2_release(event):
    requests.get(f"http://{ESP_IP}/stop")

#functions button 3
def button3_press(event):
    requests.get(f"http://{ESP_IP}/right")

def button3_release(event):
    requests.get(f"http://{ESP_IP}/stop")

root = tk.Tk()

btn = tk.Button(root, text="FORWARD", width=20, height=5)
btn.pack(padx=20, pady=20)

btn2 = tk.Button(root, text="RIGHT", width=20, height=5)
btn2.pack(padx=20, pady=20)

btn3 = tk.Button(root, text="LEFT", width=20, height=5)
btn3.pack(padx=20, pady=20)

#connect button 1
btn.bind("<ButtonPress-1>", button1_press)
btn.bind("<ButtonRelease-1>", button1_release)

btn2.bind("<ButtonPress-1>", button2_press)
btn2.bind("<ButtonRelease-1>", button2_release)

btn3.bind("<ButtonPress-1>", button3_press)
btn3.bind("<ButtonRelease-1>", button3_release)

root.mainloop()
