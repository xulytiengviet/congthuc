# Công Thức STEM · 1.0.0 RC1

**[Tải CongThucSTEM-Setup.exe](https://xulytiengviet.github.io/congthuc/CongThucSTEM-Setup.exe)** · [SHA-256](SHA256SUMS.txt) · [Hướng dẫn](https://xulytiengviet.github.io/congthuc/) · [Dùng thử trong trình duyệt](https://xulytiengviet.github.io/congthuc/demo.html)

Tiện ích COM cho Microsoft Office desktop trên Windows 10/11 x86 và x64. Một tệp cài chứa hai DLL đã biên dịch, giao diện Ribbon, 24 phương trình Office Math, 24 ảnh PNG và trình soạn ngoại tuyến. Dùng trên tài khoản Windows hiện tại. Tệp RC1 chưa ký Authenticode. Chưa có kết quả chạy trên Office thật hoặc báo cáo quét Defender được xác nhận.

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

Nếu đã chạy phiên thử 0.1, dùng GoCaiDat.cmd trong thư mục **cũ** để dừng đăng ký thử rồi đóng cửa sổ HTTPS. Nếu đã thêm tiện ích web thủ công, gỡ bản thử cũ trong My Add-ins. Chứng chỉ phát triển cũ có thể được dùng chung với dự án khác. Bản RC1 không thay đổi chứng chỉ. Chỉ khi đã xác nhận không còn dự án nào dùng chung, có thể dùng `npx office-addin-dev-certs uninstall` tại thư mục dự án cũ.

Để gỡ RC1, đóng Office và chạy lại **CongThucSTEM-Setup.exe**, chọn **No**, xác nhận **OK**. Chỉ các tệp và mục đăng ký của plugin được gỡ. Giữ lại tập tin cài đặt để dùng khi cần.

## Bản web và mã nguồn

Office web vẫn có thể dùng [manifest.xml](manifest.xml) qua Upload My Add-in nếu chính sách cho phép. Bản web dùng Office.js và cần Internet. Bản COM dành cho Windows desktop.

- windows/addin.c triển khai IDTExtensibility2, IRibbonExtensibility và IDispatch. windows/setup.c cài đặt theo tài khoản.
- windows/assets.cjs lấy mẫu từ app.js và engine.js để sinh Ribbon XML, Flat OPC và PNG cùng nguồn.
- Dành cho người biên dịch trên Linux có Python, Node.js, binutils và phông chữ hỗ trợ toán. Chạy `python -m pip install ziglang==0.13.0`, `npm install --no-save --package-lock=false @napi-rs/canvas@0.1.100`, `node check.cjs`, `python windows/build.py`. Các công cụ này chỉ cần khi tự tạo lại bộ cài.
- Kiểm thử Windows cần thử Word 32/64-bit, lưu và mở lại cả ba loại tài liệu, kiểm tra cập nhật, gỡ và khởi động lại Office.

Long Ngo · 2026

## Kiểm tra Office thật trên máy Windows

Sau khi cài, chọn **Công Thức STEM → Kiểm tra Office → OK** lần lượt trong Word, Excel và PowerPoint. Tiện ích tạo một tài liệu mới, chèn mẫu nghiệm bậc hai và đọc số đối tượng trước và sau. Hộp thoại báo ứng dụng, phiên bản, số bit, kết quả và HRESULT. Kết quả đạt cần số đếm 0 → 1. Tài liệu mới vẫn mở để kiểm tra. Tiện ích không tự lưu hoặc gửi đi.

Kiểm tra thêm bằng mắt, sửa phương trình Word, lưu DOCX, XLSX và PPTX rồi mở lại. Thử cài đè, gỡ, mở lại Office và kiểm tra tài liệu cũ. Kiểm tra chèn mẫu và quét phần mềm độc hại là hai việc riêng biệt.

## Kiểm tra gói và ký bản phát hành

- Trong bản ZIP mã nguồn, PowerShell chạy `.\windows\verify.ps1` để đối chiếu SHA-256 của EXE, xem trạng thái Authenticode và quét Defender. Thêm `-Installed` để kiểm tra cả hai DLL đã cài. Cần Microsoft Defender đang hoạt động, dữ liệu nhận dạng cập nhật và quyền quét. Script dừng nếu không quét được. Không tắt SmartScreen hoặc chính sách bảo mật Office để cài.
- Để ký, dùng máy Windows có chứng chỉ ký mã được tin cậy trong CurrentUser/My cùng Windows SDK SignTool, Python, Zig, Node, canvas và objdump. Thiết lập STEM_CERT_THUMBPRINT với thumbprint công khai và STEM_TIMESTAMP_URL với URL RFC 3161 của nhà cung cấp. Chạy `python windows/build.py --sign` để ký và xác minh hai DLL trước khi nhúng, sau đó ký và xác minh EXE. Chạy lại kiểm tra trên đúng tệp đã ký với `-Installed -RequireSigned`. Không lưu khóa riêng trong kho.
- Tham khảo [SignTool](https://learn.microsoft.com/windows/win32/seccrypto/signtool) và [Microsoft Defender](https://learn.microsoft.com/defender-endpoint/command-line-arguments-microsoft-defender-antivirus).
