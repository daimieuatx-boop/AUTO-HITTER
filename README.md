# VietQR Generator

Tạo mã QR chuyển khoản ngân hàng theo chuẩn **VietQR / NAPAS** — giao diện hiện đại, cập nhật QR theo thời gian thực.

## Tính năng

- Chọn ngân hàng với logo và tìm kiếm
- Nhập số tài khoản, tên người nhận, số tiền, nội dung
- Nút chọn nhanh số tiền: 50k, 100k, 200k, 500k, 1tr
- Xem trước QR ngay khi nhập đủ thông tin
- Tải xuống ảnh QR hoặc sao chép link
- Responsive trên mobile

## Chạy local

```bash
npm install
npm run dev
```

Mở http://localhost:5173

## Build production

```bash
npm run build
npm run preview
```

## Công nghệ

- React 19 + TypeScript + Vite
- [VietQR Quick Link API](https://www.vietqr.io/) — `img.vietqr.io`
- [VietQR Bank API](https://api.vietqr.io/v2/banks) — danh sách ngân hàng
