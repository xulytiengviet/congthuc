# Công Thức STEM · 1.0.0 RC2

**[Dùng bản web](https://xulytiengviet.github.io/congthuc/demo.html)** · [SHA-256](SHA256SUMS.txt) · [Hướng dẫn](https://xulytiengviet.github.io/congthuc/) · [Dùng thử trong trình duyệt](https://xulytiengviet.github.io/congthuc/demo.html)
Chọn **Tải về** trên [trang chủ](https://xulytiengviet.github.io/congthuc/) rồi mở CongThucSTEM.html bằng trình duyệt để dùng ngoại tuyến. Chọn **Dùng ngay** để soạn trực tuyến. Tiện ích Office có liên kết riêng và cần kết nối mạng.

Tiện ích COM cho Microsoft Office desktop trên Windows 10/11 x86 và x64. Một tệp cài chứa hai DLL đã biên dịch, giao diện Ribbon, 30 phương trình Office Math, 30 ảnh PNG và trình soạn ngoại tuyến. Dùng trên tài khoản Windows hiện tại. Tệp RC2 chưa ký Authenticode. Microsoft Defender không phát hiện mối đe dọa trong EXE và hai DLL của RC2 tại thời điểm quét. Chrome trên Windows cảnh báo hoặc chặn lượt tải từ GitHub Pages. Không bỏ qua cảnh báo và chưa nên cài RC2. Chưa có kết quả Office thật.

Phát triển bởi **Long Ngo** · [MIT 2026](LICENSE) · [Báo cáo tổng hợp](RC2-report.html) · [JSON](RC2-report.json) · [GitHub Releases](https://github.com/xulytiengviet/congthuc/releases)

## Bản web và Google Search Console

Thuộc tính URL-prefix là [https://xulytiengviet.github.io/congthuc/](https://xulytiengviet.github.io/congthuc/). Tệp xác minh Google phải được giữ nguyên tại gốc dự án. Không thay bằng tệp của tài khoản khác. Sitemap chỉ chứa trang chính và trình soạn thảo.

Nhánh gh-pages chỉ chứa các tệp có trong [danh sách triển khai](ci/web-files.txt). Không sao chép nguyên nhánh main vào Pages. URL bộ cài Windows RC2 phải trả về 404 và không chuyển hướng. Báo cáo kiểm thử RC2 cũ liên quan tới lượt tải EXE, không phải kết luận của Google về bản web. Phiên bản lịch sử được lưu riêng trên GitHub. Bản ZIP nguồn loại bộ cài khỏi gói xuất. Các lệnh kiểm tra EXE chỉ áp dụng cho bản dựng có đúng tệp tương ứng.

Sau khi sửa demo.html, style.css, engine.js hoặc app.js, chạy `python ci/offline.py` để tạo lại CongThucSTEM.html. Chạy python ci/check_pages.py để kiểm tra cấu trúc trước khi triển khai. Sau khi cập nhật gh-pages, chạy python ci/check_pages.py --live hoặc workflow Check public Pages, Google verification and Chrome để so sánh từng tệp với nội dung công khai. Kiểm thử Chrome tải HTML, so sánh nội dung và thử bài Địa lý cả trong tệp cục bộ và trên trang web. Không thay thế báo cáo Vấn đề bảo mật của Google.

## Địa lý

Mở thẻ Địa lý của trình soạn ngoại tuyến hoặc bản web. Gõ các số cách nhau bằng khoảng trắng. Có thể dùng dấu phẩy thập phân. Các nút trên Ribbon chèn công thức gốc. Ô tính thử chỉ hiển thị kết quả số.

| Dạng bài | Dữ liệu mẫu | Kết quả |
|---|---|---|
| Độ, phút, giây, dấu k | 10 15 30 1 | 10,25833333° |
| Khoảng cách phẳng x₁ y₁ x₂ y₂ (m) | 500000 1100000 503000 1104000 | 5 000 m |
| Mẫu số tỷ lệ theo độ dài thực và bản đồ cùng đơn vị | 200000 4 | 1 : 50 000 |
| Khoảng cách theo cm trên bản đồ và mẫu số | 4 50000 | 2 km |
| Nhiệt độ trung bình các thời điểm cách đều | 24 26 28 30 | 27 °C |
| Biên độ nhiệt trong kỳ | 22 25 32 29 | 10 °C |

Bắc và Đông dùng k = 1, Nam và Tây dùng k = −1. Nhập trị tuyệt đối của độ, phút và giây. Bộ đổi góc chung giới hạn 180°, cần tự kiểm tra giới hạn 90° khi nhập vĩ độ. Chỉ dùng khoảng cách Euclid cho tọa độ phẳng cùng hệ quy chiếu, cùng đơn vị.

## Cài đặt cho bản đã được xác minh

**Tạm hoãn cài RC2**. Chrome ghi nhận cảnh báo trong lượt tải thử. Giữ nguyên các lớp bảo vệ. [Bằng chứng Chrome](chrome-report.json).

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

Nếu đã chạy phiên thử 0.1, dùng GoCaiDat.cmd trong thư mục **cũ** để dừng đăng ký thử rồi đóng cửa sổ HTTPS. Nếu đã thêm tiện ích web thủ công, gỡ bản thử cũ trong My Add-ins. Chứng chỉ phát triển cũ có thể được dùng chung với dự án khác. Bản RC2 không thay đổi chứng chỉ. Chỉ khi đã xác nhận không còn dự án nào dùng chung, có thể dùng `npx office-addin-dev-certs uninstall` tại thư mục dự án cũ.

Để gỡ RC2, đóng Office và chạy lại **CongThucSTEM-Setup.exe**, chọn **No**, xác nhận **OK**. Chỉ các tệp và mục đăng ký của plugin được gỡ. Giữ lại tập tin cài đặt để dùng khi cần.

## Bản web và mã nguồn

Office web vẫn có thể dùng [manifest.xml](manifest.xml) qua Upload My Add-in nếu chính sách cho phép. Bản web dùng Office.js và cần Internet. Bản COM dành cho Windows desktop.

- windows/addin.c triển khai IDTExtensibility2, IRibbonExtensibility và IDispatch. windows/setup.c cài đặt theo tài khoản.
- windows/assets.cjs lấy mẫu từ app.js và engine.js để sinh Ribbon XML, Flat OPC và PNG cùng nguồn.
- Dành cho người biên dịch trên Linux có Python, Node.js, binutils và phông chữ hỗ trợ toán. Chạy `python -m pip install ziglang==0.13.0`, `npm install --no-save --package-lock=false @napi-rs/canvas@0.1.100`, `node check.cjs`, `python windows/build.py`. Các công cụ này chỉ cần khi tự tạo lại bộ cài.
- Kiểm thử Windows cần thử Word 32/64-bit, lưu và mở lại cả ba loại tài liệu, kiểm tra cập nhật, gỡ và khởi động lại Office.

Long Ngo · MIT · 2026

## Kiểm tra Office thật trên máy Windows

Sau khi cài, chọn **Công Thức STEM → Kiểm tra Office → OK** lần lượt trong Word, Excel và PowerPoint. Tiện ích tạo một tài liệu mới, chèn mẫu tọa độ DMS và đọc số đối tượng trước và sau. Hộp thoại báo ứng dụng, phiên bản, số bit, kết quả và HRESULT. Kết quả đạt cần số đếm 0 → 1. Tài liệu mới vẫn mở để kiểm tra. Tiện ích không tự lưu hoặc gửi đi.

Kiểm tra thêm bằng mắt, sửa phương trình Word, lưu DOCX, XLSX và PPTX rồi mở lại. Thử cài đè, gỡ, mở lại Office và kiểm tra tài liệu cũ. Kiểm tra chèn mẫu và quét phần mềm độc hại là hai việc riêng biệt.

## Kiểm tra gói và ký bản phát hành

- Trong bản ZIP mã nguồn, PowerShell chạy `.\windows\verify.ps1` để đối chiếu SHA-256 của EXE, xem trạng thái Authenticode và quét Defender. Thêm `-Installed` để kiểm tra cả hai DLL đã cài. Cần Microsoft Defender đang hoạt động, dữ liệu nhận dạng cập nhật và quyền quét. Script dừng nếu không quét được. Không tắt SmartScreen hoặc chính sách bảo mật Office để cài.
- Để ký, dùng máy Windows có chứng chỉ ký mã được tin cậy trong CurrentUser/My cùng Windows SDK SignTool, Python, Zig, Node, canvas và objdump. Thiết lập STEM_CERT_THUMBPRINT với thumbprint công khai và STEM_TIMESTAMP_URL với URL RFC 3161 của nhà cung cấp. Chạy `python windows/build.py --sign` để ký và xác minh hai DLL trước khi nhúng, sau đó ký và xác minh EXE. Chạy lại kiểm tra trên đúng tệp đã ký với `-Installed -RequireSigned`. Không lưu khóa riêng trong kho.
- Tham khảo [SignTool](https://learn.microsoft.com/windows/win32/seccrypto/signtool) và [Microsoft Defender](https://learn.microsoft.com/defender-endpoint/command-line-arguments-microsoft-defender-antivirus).

## Kết quả kiểm nghiệm sau phát hành

- [Microsoft Defender](https://github.com/xulytiengviet/congthuc/actions/runs/52674913805) đã quét EXE và hai DLL với bộ nhận diện 1.469.20.0. Báo cáo gốc audit.json được tạo trước lần quét này.
- [Google Chrome trên Windows](https://github.com/xulytiengviet/congthuc/actions/runs/52674671417) quan sát lượt tải qua GitHub Pages. Đây không phải chứng nhận của Google, cũng không bảo đảm mọi máy đều nhận cùng kết quả.
- [Kiểm thử trình duyệt](https://github.com/xulytiengviet/congthuc/actions/runs/52674456469) dùng API Office mô phỏng. Cần chạy kiểm tra trong từng ứng dụng Office desktop để có bằng chứng thực tế.

## Quy trình RC2

1. **Đóng gói**. Chạy `python windows/build.py` rồi `python windows/audit.py`. Kiểm tra cùng mã nguồn, thứ tự mẫu, ảnh, XML, hai DLL và installer. SHA-256 dùng đối chiếu dữ liệu. Authenticode xác minh danh tính người ký. Mỗi lần ký lại phải tạo lại dữ liệu băm.
2. **Microsoft Artifact Signing**. Workflow Package and optionally sign STEM chạy tự động khi nguồn thay đổi. Cấu hình môi trường GitHub `artifact-signing` chỉ cho main, có người duyệt, Azure OIDC với quyền Certificate Profile Signer trên hồ sơ Public Trust, secrets AZURE_CLIENT_ID, AZURE_TENANT_ID, AZURE_SUBSCRIPTION_ID và variables STEM_ENDPOINT, STEM_ACCOUNT, STEM_PUBLIC_TRUST_PROFILE. Chọn Run workflow và public_trust khi có hồ sơ hợp lệ. Ký DLL, đóng gói rồi ký EXE với SHA-256 và RFC 3161. Đối chiếu danh tính Publisher trong windows-report.json. Không dùng Private Trust để công bố bản được Windows tin cậy công khai. [Điều kiện địa lý](https://learn.microsoft.com/azure/artifact-signing/quickstart).
3. **Defender**. Workflow Windows installer checks quét EXE trong kho. Workflow đóng gói chạy kiểm tra riêng cho bản vừa tạo gồm EXE và hai DLL. Mỗi báo cáo chỉ áp dụng cho các hash ghi trong chính báo cáo. Máy không có Defender hoạt động sẽ báo thiếu kết quả.
4. **Chrome**. Chỉ kiểm tra tải xuống cho bản phát hành mới đã được duyệt. Trang web không phân phối EXE RC2. Nếu Chrome cảnh báo, dừng và ghi Warning hoặc Blocked. Khi được cung cấp tùy chọn quét sâu, cân nhắc chính sách chia sẻ tệp với Google. Không có cảnh báo chỉ là quan sát lúc tải, không phải chứng nhận sạch. [Hướng dẫn Google](https://support.google.com/chrome/answer/6261569).
5. **Office thật**. Lần lượt chọn Kiểm tra Office trong Word, Excel, PowerPoint. Sau khi xác nhận, plugin lưu `office-Word.json`, `office-Excel.json`, `office-PowerPoint.json` tại `%LOCALAPPDATA%\LongNgo.CongThucSTEM`. Mỗi lần ghi đè kết quả ứng dụng tương ứng, không chứa văn bản tài liệu. Chỉ chấp nhận bản ghi khớp SHA-256 của DLL. Báo cáo tự tạo được giữ lại sau gỡ để đối chiếu.
6. **Tổng hợp**. Từ thư mục giải nén mã nguồn có cùng EXE, chạy `.\windows\verify.ps1 -Installed` để ghi `windows-report.json`. Khi có quan sát thực tế từ Chrome, có thể thêm `-Chrome NoWarning -ChromeFile "đường dẫn tệp vừa tải" -ChromeUrl "URL HTTPS thực tế" -ChromeVersion "phiên bản thực tế"`. Nếu bị chặn, dùng `-Chrome Blocked` cùng URL và phiên bản, không chạy tệp bị chặn. Không ghi dữ liệu tài khoản vào URL. Chỉ dùng `-RequireSigned` cho gói đã ký.
7. **GitHub Releases**. Workflow Publish reviewed RC2 đối chiếu EXE đã duyệt với release-rc2.json rồi tạo prerelease `v1.0.0-rc.2` khi tệp này thay đổi trên main hoặc khi chạy thủ công. Đính kèm EXE, LICENSE, SHA256SUMS.txt và audit.json. Đây là kênh thử nghiệm, không tự nâng thành stable. Trước khi phát hành chính thức, kiểm tra lại chữ ký, quét và thử trên đúng các byte cuối cùng, gồm cả mở lại DOCX/XLSX/PPTX.
