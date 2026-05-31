#!/usr/bin/env python3
import cv2
import numpy as np
from pathlib import Path

def extract_and_pack_frames(video_path, output_path, target_width=128, target_height=64):
    cap = cv2.VideoCapture(str(video_path))
    if not cap.isOpened():
        print(f"Error: Cannot open {video_path}")
        return False

    fps = cap.get(cv2.CAP_PROP_FPS)
    total_frames = int(cap.get(cv2.CAP_PROP_FRAME_COUNT))
    print(f"Video: {total_frames} frames @ {fps:.1f} FPS")
    print(f"Target: {target_width}x{target_height} per frame")

    output_data = bytearray()
    frame_count = 0

    while True:
        ret, frame = cap.read()
        if not ret:
            break

        if len(frame.shape) == 3:
            gray = cv2.cvtColor(frame, cv2.COLOR_BGR2GRAY)
        else:
            gray = frame

        resized = cv2.resize(gray, (target_width, target_height), interpolation=cv2.INTER_AREA)
        _, binary = cv2.threshold(resized, 128, 255, cv2.THRESH_BINARY)
        pixels = binary.flatten()

        frame_bytes = bytearray()
        for i in range(0, len(pixels), 8):
            byte = 0
            for j in range(8):
                if i + j < len(pixels) and pixels[i + j] > 127:
                    byte |= (1 << (7 - j))
            frame_bytes.append(byte)

        output_data.extend(frame_bytes)
        frame_count += 1

        if frame_count % 50 == 0:
            print(f"  Processed {frame_count}/{total_frames} frames ({len(output_data)} bytes)")

    cap.release()

    with open(output_path, 'wb') as f:
        f.write(output_data)

    print(f"\nOutput: {output_path}")
    print(f"Frames: {frame_count}")
    print(f"Total size: {len(output_data)} bytes")
    print(f"Duration: {frame_count / fps:.1f}s @ {fps:.1f} FPS")
    return frame_count, len(output_data)

if __name__ == '__main__':
    video_path = Path("./videos/your_video.mp4")
    output_path = Path("./data/video.bin")

    if video_path.exists():
        extract_and_pack_frames(video_path, output_path)
    else:
        print(f"Error: {video_path} not found")
        print("Place your video at: ./videos/your_video.mp4")
