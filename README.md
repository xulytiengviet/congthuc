# Công Thức STEM · 0.2.0 Beta

**[Tải CongThucSTEM-Setup.exe](https://xulytiengviet.github.io/congthuc/CongThucSTEM-Setup.exe)** · [SHA-256](SHA256SUMS.txt) · [Hướng dẫn](https://xulytiengviet.github.io/congthuc/) · [Dùng thử trong trình duyệt](https://xulytiengviet.github.io/congthuc/demo.html)

Tiện ích COM cho Microsoft Office desktop trên Windows 10/11 x86 và x64. Một tệp cài chứa hai DLL đã biên dịch, giao diện Ribbon, 24 phương trình Office Math, 24 ảnh PNG và trình soạn ngoại tuyến. Dùng trên tài khoản Windows hiện tại. Tệp beta chưa ký Authenticode và chưa được kiểm thử trên Office thật.

## Cài đặt

1. Lưu tài liệu và đóng Word, Excel, PowerPoint. Nếu đã chạy bản 0.1, xem phần chuyển phiên bản bên dưới.
2. Chạy **CongThucSTEM-Setup.exe** và chọn **Yes** để cài hoặc cập nhật. Nếu Windows hoặc chính sách cơ quan chặn tệp, hãy kiểm tra với quản trị viên. Có thể so sánh kết quả `Get-FileHash .\CongThucSTEM-Setup.exe` với SHA256SUMS.txt.
3. Mở Word ở chế độ bình thường, tạo tài liệu DOCX trống và chọn thẻ **Công Thức STEM**. Excel và PowerPoint dùng chung thư viện. Nếu thiếu thẻ, kiểm tra File → Options → Add-ins → Manage → COM Add-ins → Go. Xem mục Disabled Items nếu Office báo lỗi tải. Không tắt Trust Center.

Bộ cài ghi vào %LOCALAPPDATA%\LongNgo.CongThucSTEM và đăng ký LongNgo.CongThucSTEM trong HKCU\Software\Classes cùng HKCU\Software\Microsoft\Office\{Word,Excel,PowerPoint}\Addins. Không cần dịch vụ nền, Internet, Node.js hoặc chứng chỉ localhost. Dữ liệu được đóng gói theo phiên bản. Chạy lại bản cài mới để cập nhật cả ba ứng dụng.

## Sử dụng

- Word → **Toán học → Nghiệm bậc hai**. Dùng Equation để sửa. Văn bản đang chọn có thể bị thay thế.
- Excel → chọn ô → **Hóa học → Ion sunfat**. Ảnh được nhúng tại vị trí ô, không phải hàm tính.
- PowerPoint → chọn slide trong chế độ Normal → **Vật lý → Động năng**. Di chuyển và chỉnh kích thước ảnh đã chèn.
- **Sinh học** có Hardy–Weinberg, tần số alen, quang hợp, hô hấp, mật độ và hiệu suất sinh thái.
- **Soạn công thức** mở trang HTML cục bộ trong trình duyệt mặc định. Chọn mẫu, sửa cú pháp như `\frac{a}{b}` hoặc Ca(OH)2, lưu JSON hoặc tải PNG rồi chèn qua Insert → Pictures. Nút mẫu chèn trực tiếp, nội dung tùy chỉnh trong trình duyệt cần chèn thủ công. Không tự đồng bộ nội dung tài liệu qua mạng.

## Chuyển từ 0.1 và gỡ

Nếu đã chạy phiên thử 0.1, dùng GoCaiDat.cmd trong thư mục **cũ** để dừng đăng ký thử rồi đóng cửa sổ HTTPS. Nếu đã thêm tiện ích web thủ công, gỡ bản thử cũ trong My Add-ins. Chứng chỉ phát triển cũ có thể được dùng chung với dự án khác. Bản 0.2 không thay đổi chứng chỉ. Chỉ khi đã xác nhận không còn dự án nào dùng chung, có thể dùng `npx office-addin-dev-certs uninstall` tại thư mục dự án cũ.

Để gỡ 0.2, đóng Office và chạy lại **CongThucSTEM-Setup.exe**, chọn **No**, xác nhận **OK**. Chỉ các tệp và mục đăng ký của plugin được gỡ. Giữ lại tập tin cài đặt để dùng khi cần.

## Bản web và mã nguồn

Office web vẫn có thể dùng [manifest.xml](manifest.xml) qua Upload My Add-in nếu chính sách cho phép. Bản web dùng Office.js và cần Internet. Bản COM dành cho Windows desktop.

- windows/addin.c triển khai IDTExtensibility2, IRibbonExtensibility và IDispatch. windows/setup.c cài đặt theo tài khoản.
- windows/assets.cjs lấy mẫu từ app.js và engine.js để sinh Ribbon XML, Flat OPC và PNG cùng nguồn.
- Dành cho người biên dịch trên Linux có Python, Node.js, binutils và phông chữ hỗ trợ toán. Chạy `python -m pip install ziglang==0.13.0`, `npm install --no-save --package-lock=false @napi-rs/canvas@0.1.100`, `node check.cjs`, `python windows/build.py`. Các công cụ này chỉ cần khi tự tạo lại bộ cài.
- Kiểm thử Windows cần thử Word 32/64-bit, lưu và mở lại cả ba loại tài liệu, kiểm tra cập nhật, gỡ và khởi động lại Office.

Long Ngo · 2026
