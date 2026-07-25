# Auto Tune LIVE (JUCE / C++)

Auto Tune LIVE là ứng dụng standalone cho Windows theo triết lý:

- Chọn Micro
- Chọn Output
- Nhấn START
- Hát

Ứng dụng tự động phân tích realtime để:

- Detect pitch (YIN)
- Detect key/scale động (Krumhansl profile)
- Ước lượng BPM, phân đoạn verse/hook
- Suy luận profile vocal (Rap Trap / Pop / Ballad / Hyperpop / EDM)
- Tự điều biến độ mạnh tune theo profile

## Stack kỹ thuật

- C++20
- JUCE 7 (FetchContent qua CMake)
- JUCE DSP modules
- CMake (Visual Studio 2022 compatible)

## Build nhanh (Windows)

```bash
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
```

## Tạo installer 1 file `.exe` (NSIS)

Sau khi đã có bản build chạy được:

```bash
./packaging/windows/build-installer.sh
```

Installer sẽ được tạo tại:

```text
Auto-Tune-LIVE-Setup.exe
```

## UI triết lý tối giản

- MIC selector
- OUTPUT selector
- Auto Detect Key (hiển thị Major/Minor realtime)
- START/STOP lớn
- Tune Strength (0..100, default 90)
- Warm toggle
- Air toggle
- Harmony (OFF / 2 Voice / 3 Voice)
- Reverb (0..100)
- Delay (0..100)
- Monitor ON/OFF
- Mic / Music / Master volume

Không hiển thị tham số kỹ thuật phức tạp như retune speed, humanize, buffer size, sample rate...
Nút `SETTINGS` mở panel audio để chọn backend/driver và buffer khi cần giảm latency sâu.

## Profile âm thanh "Hoa Vinh-style Live" (adaptive)

Dựa trên các nguồn công khai về việc dùng auto-tune khi livestream và thói quen setup live vocal phổ biến:

- Tune strength mặc định cao (92)
- Tune strength mặc định cao (96)
- Pitch correction bám nốt nhanh hơn ở hook/điệp khúc
- Warm/Air bật sẵn ở mức vừa để vocal dày và sáng
- Reverb/Delay dùng thang điều khiển perceptual để người dùng kéo dễ hơn, vẫn có adaptive profile nhẹ ở vùng giữa

Các tham số kỹ thuật chi tiết vẫn bị ẩn khỏi UI; engine tự xử lý realtime.

## Tối ưu Focusrite Scarlett 2i2 Gen 2

Engine cố định setup realtime mặc định:

- Sample rate: 48 kHz
- Buffer: 64 samples
- Stereo output

Nếu driver hỗ trợ ASIO chuẩn, đây là mức đủ thấp cho hát live.

## Cấu trúc source

```text
src/
  app/      JUCE application bootstrap
  ui/       Main window + minimalist dark UI
  audio/    Audio device + live processing callback
  dsp/      Pitch/key detection, autotune core, color FX
  model/    Shared state + enums
docs/
  ARCHITECTURE.md
```

## Ghi chú

Đây là nền tảng kiến trúc realtime có thể mở rộng lên mức production:

- Thay thế pitch shifter hiện tại bằng PSOLA/phase vocoder chất lượng cao hơn
- Gắn CREPE/ML runtime cho detection chính xác hơn
- Thêm module WORLD vocoder/Rubber Band cho mode nâng cao
- Thêm regression benchmark latency/CPU tự động

## Troubleshooting "không có tác dụng"

- Nhấn `START` và đảm bảo nút chuyển thành `STOP`.
- Trên Focusrite Scarlett, tắt **Direct Monitor** để tránh nghe giọng khô bypass.
- Nếu mic cắm Input 2, app đã tự ưu tiên channel có tín hiệu mạnh hơn (1 hoặc 2).
- App ưu tiên driver **ASIO** khi chọn thiết bị để giảm độ trễ monitor.
