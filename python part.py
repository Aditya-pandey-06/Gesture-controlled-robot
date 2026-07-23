import cv2
import mediapipe as mp
import socket
import time

ESP32_IP = "192.168.1.9" 
PORT = 80

mpHands = mp.solutions.hands
hands = mpHands.Hands()
mpDraw = mp.solutions.drawing_utils

cap = cv2.VideoCapture(0)
last_command = None

def send_command(command_byte):
    try:
        s = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        s.settimeout(1.5) 
        s.connect((ESP32_IP, PORT))
        s.send(command_byte)
        s.close()
    except Exception as e:
        print(f"⚠️ Socket error: {e}")

while True:
    ret, frame = cap.read()
    if not ret:
        print("❌ Failed to grab frame")
        continue
    frameRGB = cv2.cvtColor(frame, cv2.COLOR_BGR2RGB)
    results = hands.process(frameRGB)

    try:
        if results.multi_hand_landmarks:
            for handLms in results.multi_hand_landmarks:
                thumb_tip = handLms.landmark[4]
                index_tip = handLms.landmark[8]



                x_threshold = 0.05
                y_threshold = 0.05
                x_diff = thumb_tip.x - index_tip.x
                y_diff = thumb_tip.y - index_tip.y

            if abs(y_diff) > y_threshold and abs(x_diff) < x_threshold:
                if y_diff < 0:
                    if last_command != b'1':
                        print("👍 Thumbs Up → Motor ON")
                        send_command(b'1')
                        last_command = b'1'
                else:
                    if last_command != b'0':
                        print("👎 Thumbs Down → Motor OFF")
                        send_command(b'0')
                        last_command = b'0'

                
            elif abs(x_diff) > x_threshold and abs(y_diff) < y_threshold:
                if x_diff < 0:
                    if last_command != b'3':
                        print("👈 LEFT → LEFT")
                        send_command(b'3')
                        last_command = b'3'
                else:
                    if last_command != b'2':
                        print("👉 RIGHT → RIGHT")
                        send_command(b'2')
                        last_command = b'2'

                mpDraw.draw_landmarks(frame, handLms, mpHands.HAND_CONNECTIONS)

        cv2.imshow("Hand Tracking", frame)

    except Exception as e:
        print("⚠️ Error in processing:", e)

    if cv2.waitKey(1) & 0xFF == ord('q'):
        break

    time.sleep(0.03)

cap.release()
cv2.destroyAllWindows()
