# Công Thức STEM · 0.1.0 Beta

Tiện ích Office tiếng Việt của Long Ngo cho giáo viên, sinh viên và người soạn tài liệu khoa học. 24 mẫu, mỗi môn 6 mẫu. Bản thử nghiệm chưa xác nhận trên Office thật.

**[Tải bộ cài thử và mã nguồn ZIP](https://github.com/xulytiengviet/congthuc/archive/refs/heads/main.zip)** · [Trang hướng dẫn khi Pages hoạt động](https://xulytiengviet.github.io/congthuc/) · [Báo lỗi](https://github.com/xulytiengviet/congthuc/issues)

## Dùng ngay sau khi giải nén

Mở **index.html** để đọc hướng dẫn hoặc **demo.html** để soạn ngoại tuyến. Chọn môn và mẫu, sửa mã, tải PNG nền trong suốt. Chọn **Lưu mã** để lưu JSON rồi **Mở mã** để tiếp tục chỉnh sửa. Đổi mẫu sẽ thay nội dung hiện tại.

| Môn | Cách nhập |
|---|---|
| Toán | `x_{1,2} = \frac{−b ± \sqrt{b^2 − 4ac}}{2a}` |
| Vật lý | `E_k = \frac{1}{2}mv^2` |
| Hóa học | `Ca(OH)2`, `K4[Fe(CN)6]`, `SO4^{2−}`, `CuSO4·5H2O`, `2H2 + O2 -> 2H2O` |
| Sinh học | `p = \frac{2N_{AA} + N_{Aa}}{2N}` |

## Windows · cài thử trên máy cá nhân

1. Cài [Node.js LTS](https://nodejs.org/) kèm npm. Cần Office desktop có hỗ trợ Office.js, Internet để tải thư viện và quyền cài chứng chỉ phát triển trên máy. Đóng tài liệu quan trọng trước khi thử.
2. Giải nén toàn bộ ZIP, chạy **CaiDat.cmd** và chọn Y. Script chạy npm install, khởi động HTTPS tại localhost cổng 3434 và dùng công cụ phát triển Office của Microsoft. Xem kỹ yêu cầu tin cậy chứng chỉ localhost. Nếu máy do tổ chức quản lý, dùng kênh triển khai được quản trị viên cho phép.
3. Chờ cửa sổ Cong Thuc HTTPS báo Ready rồi nhấn phím trong cửa sổ cài đặt. Chọn ứng dụng khi công cụ hỏi. Giữ máy chủ mở. Nếu cần chọn cụ thể, chạy `npm run sideload -- --app word` trong thư mục dự án, thay word bằng powerpoint hoặc excel. Nếu đăng ký tự động thất bại, dùng **local.xml** với thư mục mạng theo [hướng dẫn Microsoft](https://learn.microsoft.com/office/dev/add-ins/testing/create-a-network-shared-folder-catalog-for-task-pane-and-content-add-ins) và giữ máy chủ chạy.
4. Để chạy lại máy chủ, dùng `npm start`. Gỡ đăng ký thử bằng **GoCaiDat.cmd**, đóng cửa sổ máy chủ. Nếu không có dự án khác dùng chung chứng chỉ phát triển, có thể chạy `npx office-addin-dev-certs uninstall` trước khi xóa thư mục. Gỡ thủ công mục trong My Add-ins nếu đã cài theo cách đó.

## Office trên web và triển khai HTTPS

Kiểm tra [pane.html](https://xulytiengviet.github.io/congthuc/pane.html) trước. Nếu lỗi 404, chủ kho chọn Settings → Pages → Deploy from a branch → gh-pages → / (root) → Save. Khi cập nhật, đồng bộ gh-pages từ main. Với máy chủ HTTPS riêng, thay cả URL icon và SourceLocation trong manifest.xml. Không dùng đồng thời hai manifest có cùng ID.

Trong Office web mở tài liệu trống ở chế độ chỉnh sửa → Home → Add-ins → More Add-ins → My Add-ins → Upload My Add-in → chọn **manifest.xml** → Upload. Tùy chọn phụ thuộc chính sách tài khoản. Xem [hướng dẫn cài thử](https://learn.microsoft.com/office/dev/add-ins/testing/sideload-office-add-ins-for-testing).

- **Word** · Đặt con trỏ, chọn Chèn vào Word. Kiểm tra và chỉnh bằng Equation. Vùng chọn có thể bị thay thế. Chọn chèn ảnh nếu Office từ chối OOXML.
- **PowerPoint** · Chọn slide, thoát chế độ nhập văn bản rồi chèn PNG.
- **Excel** · Chọn ô rồi chèn ảnh nổi ở góc ô. Cần ExcelApi 1.9. Ảnh không phải hàm bảng tính.

## Giới hạn và kiểm thử

Mã nguồn tự viết. Bộ phân tích hỗ trợ một phần cú pháp LaTeX, ký tự Unicode, nhóm {}, căn, phân số và chỉ số. Tối đa 500 ký tự trên một dòng. Chế độ Hóa chỉ tự hạ số sau chữ cái và dấu đóng ngoặc tròn hoặc vuông. Ghi điện tích bằng ^{...}. Chưa có OCR, ma trận, cân bằng phản ứng, kiểm tra khoa học hoặc đọc ngược từ đối tượng Office.

engine.js tạo cây biểu thức dùng chung cho canvas và OOXML. app.js quản lý giao diện và gọi Office.js. Quyền ReadWriteDocument phục vụ thao tác trên vùng chọn và trang tính. Mã ứng dụng không gửi công thức đến máy chủ. pane.html tải Office.js từ Microsoft. demo.html hoạt động độc lập.

- `node check.cjs` kiểm tra mẫu, đầu vào sai và ba API giả lập, xuất XML từng dòng.
- `python -m pip install playwright`, `python -m playwright install chromium`, `python test.py` kiểm tra trình duyệt. Chạy trong thư mục dự án.
- Khi thử Office thật, lưu rồi mở lại DOCX để kiểm tra khả năng sửa phân số, kiểm tra vị trí ảnh trong XLSX và độ rõ khi trình chiếu PPTX.
