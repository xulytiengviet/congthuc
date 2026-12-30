# Công Thức STEM 1.0 RC3 · Long Ngo

Bản thử nghiệm chưa ký Authenticode cho Office desktop Windows x86/x64. Chưa kiểm thử trong Office thật. Chrome hoặc SmartScreen có thể cảnh báo. Nếu bị chặn, giữ nguyên bảo vệ và dùng [trình soạn web](https://xulytiengviet.github.io/congthuc/demo.html).

1. Tải CongThucSTEM-Setup.exe từ mục Assets của bản RC3. Đối chiếu kết quả `Get-FileHash .\CongThucSTEM-Setup.exe -Algorithm SHA256` với SHA256SUMS.txt cùng bản phát hành.
2. Lưu tài liệu và đóng Word, Excel, PowerPoint. Chạy EXE bằng tài khoản thường, chọn **Yes** để cài hoặc cập nhật. Không cần localhost.
3. Mở từng ứng dụng, chọn **Công Thức STEM → Kiểm tra Office**. Phép thử tạo tài liệu mới. Kiểm tra mẫu được chèn rồi đóng tài liệu thử. Báo cáo nằm tại `%LOCALAPPDATA%\LongNgo.CongThucSTEM\office-*.json`.
4. Đặt con trỏ trong Word để chèn phương trình chỉnh sửa được. Trong Excel chọn ô, trong PowerPoint chọn trang chiếu để chèn ảnh PNG. Có 30 mẫu thuộc 5 môn.
5. Để gỡ, đóng Office, chạy lại bộ cài rồi chọn **No** và xác nhận.

Báo cáo windows-report.json ghi lại lần quét Defender trên máy dựng. Kiểm tra COM chỉ gọi DLL và đọc Ribbon, chưa xác minh Office nạp tiện ích. Không dùng EXE trong cây mã nguồn cũ RC2.
