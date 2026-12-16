# AI DECLARATION

### `1. PERSONAL INFORMATION`
* **Student name:** *`Nguyễn Phương Hoàng Minh`*
* **Team:** *`Group 6`*
* **Project:** *`Personal Finance Manager`*
* **Course:** *`Introduction to Computer Science (CS160)`*
* **Roles & Responsibilities:** *Defined data models and implemented core logic for `Wallet`, `Transaction`(including `Income & Expense records`), and `InputValidator`; additionally developed transaction editing logic and a console UI for `Transaction management`.*

### `2. AI ROLES`
1.  **Learning support:** familarizing with `Git & GitHub`, studying `classes and templates`, and how to set up a function according to its purpose.
2.  **Logic review and debugging:** identifying what is wrong, where, and why, and how to fix it.
3.  **Propose failure-inducing test cases:** *Suggesting edge cases to find bugs in my code (especially for `parsing input`)*

### `3. AI Chat Logs`
### **`MODELS:`** `Gemini 4 Hydrogen`
1.  #### **Week 0: Git&GitHub and Class & Template**
    - [**Prompt:**] *Tôi chuẩn bị làm một dự án lập trình nhưng chưa biết Git & GitHub là gì. Hãy giải thích ngắn gọn Git & GitHub là gì, sau đó liệt kê những thao tác cần thiết khi làm dự án.*
    - [`AI`]:
      1. **Git & GitHub là gì?**
        * Git là công cụ chạy trên máy bạn, lưu lại lịch sử thay đổi của code để xem lại hoặc quay về bản cũ.
        * GitHub là trang web lưu kho code (repository) Git trên mạng, giúp sao lưu, chia sẻ và làm việc nhóm.
      2. **Các thao tác cần thiết**
        - **Cài đặt (làm một lần):** cài Git, tạo tài khoản GitHub, rồi khai báo tên và email:
            ```bash
            git config --global user.name "Tên của bạn"
            git config --global user.email "email@example.com"
            ```
        - **Bắt đầu dự án:** tạo repository trên GitHub, rồi tải về máy:
            ```bash
            git clone <link-repo>
            cd <tên-repo>
            ```
        - **Làm việc hằng ngày:** 
            ```bash
            git pull                      # lấy bản mới nhất
            git status                    # xem file đã thay đổi
            git add .                     # chọn các thay đổi để lưu
            git commit -m "Mô tả ngắn"    # lưu một phiên bản
            git push                      # đẩy lên GitHub
            ```
        - **Khi làm nhóm hoặc thử tính năng mới:**
            ```bash
            git switch -c ten-nhanh       # tạo và chuyển sang nhánh mới
            git push -u origin ten-nhanh  # đẩy nhánh lên GitHub
            ``` 
\
\
    -  [**Prompt:**] *Đây là lần đầu tôi tiếp xúc với lập trình dự án, chưa biết nhiều về Class và Template Hãy giải thích cấu trúc của một Class và Template gồm những gì.*
    - [`AI`]:
    1. **Class:**
        - Data members: thuộc tính.
        - Member functions: constructor, destructor, getter/setter và các hàm xử lý.
        - Access specifier: private, protected, public quy định ai được truy cập.

                ```cpp
                class TenClass {
                    private:              // dữ liệu được giấu
                    int a;            // data members (thuộc tính)
                public:
                    TenClass();       // constructor: khởi tạo
                    ~TenClass();      // destructor: dọn dẹp

                    int getA() const; // getter
                    void setA(int v); // setter
                    void tenHamKhac(); // hàm xử lý riêng
                };                    // nhớ dấu ;
                ```
\
\
    2. **Template:** *Template là khuôn mẫu cho kiểu dữ liệu: viết code một lần, dùng được cho nhiều kiểu (int, float, string...). Có hai loại.*
    - **Function template:**

            ```cpp
            template <typename T>            // T là "kiểu chưa xác định"
            T maxOf(T a, T b) {
            return (a > b) ? a : b;
            }

            maxOf(3, 5);        // T = int
            maxOf(2.5, 1.2);    // T = double
            ```
\
\
    - **Class template:**

        ```cpp
        template <typename T>
        class Stack {
        private:
        T arr[100];
        int count = 0;
        public:
            void push(T value) { arr[count++] = value; }
            T top() const { return arr[count - 1]; }
            bool empty() const { return count == 0; }
        };

        Stack<int> s1;        // stack chứa int
        Stack<string> s2;     // stack chứa string  
        ```
\
\
2.  #### **Week 1,4, 5: Wallet & Transaction Entities**\
* **[`WEEK 1`]:**
    - [**Promtp:**] *Ngoài các hàm constructor, getter, và setter cho Wallet. Hãy cho tôi biết còn các hàm cần thiết nào khác của Wallet mà tôi chưa viết không?*
    - [`AI`]: Ngoài constructor, getter và setter cơ bản, bạn nên bổ sung thêm các hàm xử lý nghiệp vụ cốt lõi vào class Wallet:
        - Kiểm tra khớp ID ví: Đối chiếu một mã ID truyền vào với ID của ví hiện tại, giúp thuận tiện khi duyệt danh sách để tìm kiếm hoặc xác nhận ví tồn tại trước khi giao dịch.
        - Nạp tiền vào ví: Xử lý cộng thêm một khoản tiền vào số dư hiện tại khi có giao dịch thu nhập hoặc nhận tiền chuyển khoản.
        - Rút tiền khỏi ví: Xử lý trừ một khoản tiền khi có giao dịch chi tiêu hoặc chuyển tiền đi. Bên trong cần kiểm tra xem số dư hiện tại có đủ hay không rồi mới thực hiện trừ, sau đó trả về kết quả thành công hay thất bại.
        - Hiển thị thông tin ví: Xuất các thông tin chi tiết của ví (ID, tên ví, số dư) ra màn hình console.
\ 
\
    - [**Prompt:**] *Kiểm tra xem các member function trong Wallet và Transaction có hoạt động được không, cần cải thiện gì?*
    - [`AI`]: Các hàm trong Wallet và Transaction chạy được ở trường hợp cơ bản nhưng còn 4 lỗi tiềm ẩn cần khắc phục:
        -   Chưa chặn số âm khi nạp/rút tiền (Wallet): Nếu truyền amount <= 0 vào hàm rút tiền, điều kiện kiểm tra số dư vẫn đúng và vô tình cộng thêm tiền vào ví. Cần thêm if (amount <= 0) return false; ở đầu cả hàm nạp và rút.
        -   Sai số dấu phẩy động (double): So sánh trực tiếp amount <= BALANCE dễ báo thiếu tiền oan hoặc làm số dư âm cực nhỏ (-1e-16) do sai số thập phân. Nên cộng thêm một khoảng epsilon nhỏ (như 0.0001) khi so sánh và ép về 0.0 nếu kết quả trừ nhỏ hơn 0.
        -   Thiếu từ khóa const: Các hàm chỉ đọc dữ liệu (như kiểm tra ID, getter, hiển thị) cần thêm const ở cuối để không bị lỗi biên dịch khi truyền đối tượng dưới dạng const &.
        -   Thiếu kiểm tra hợp lệ ở Transaction: Các hàm gán/sửa giao dịch chưa chặn số tiền <= 0, loại giao dịch sai hoặc định dạng ngày không hợp lệ trước khi lưu.

* **[`WEEK 4`]:**
    - [**Prompt:**] *Enum gồm các trạng thái inter-Wallet transfer của tôi còn thiếu xót trường hợp gì chưa liệt kê, trả lời ngắn gọn?*
    - [`AI`]: *Bên cạnh các trạng thái cơ bản như thành công, sai số tiền, hay không tìm thấy ví, bạn nên bổ sung thêm 2 trạng thái sau để bao quát đủ các lỗi khi chuyển tiền liên ví:*
        - TRANSFER_SAME_WALLET (Trùng ví nguồn và ví đích): Chặn trường hợp người dùng chọn cùng một ID ví để tự chuyển cho chính nó.
        - TRANSFER_INSUFFICIENT_FUNDS (Không đủ số dư): Báo hiệu ví nguồn không đủ tiền để thực hiện giao dịch.

    - [**Prompt:**] *insufficient funds khác gì so với invalid amount?*
    - [`AI`]: *Hai trạng thái này tách biệt hoàn toàn về nguyên nhân lỗi để dễ thông báo chính xác cho người dùng:*
        -   TRANSFER_INVALID_AMOUNT: Lỗi do bản thân con số nhập vào không hợp lệ (ví dụ: nhập số âm -50000 hoặc bằng 0), chưa cần quan tâm đến việc trong ví đang có bao nhiêu tiền.
        -   TRANSFER_INSUFFICIENT_FUNDS: Số tiền nhập vào là hợp lệ (> 0), nhưng vượt quá số dư hiện có của ví nguồn nên không thể thực hiện giao dịch.

    - [**Promtp:**] *Hàm handleWalletTransfer của tôi còn cần phải thiện điều gì?*
    - [`AI`]: *Hàm handleWalletsTransfer của bạn đã xử lý luồng chính khá mạch lạc và bao quát đủ các mã lỗi, nhưng xét về trải nghiệm người dùng (CLI) và độ an toàn luồng nhập liệu thì vẫn còn 3 điểm cần cải thiện:*
        -   Thiếu cơ chế hủy (Cancel) giữa chừng: Người dùng bị ép nhập đủ cả 3 thông tin mới thoát được nếu lỡ chọn nhầm chức năng. Nên cho phép nhập 0 hoặc -1 ở bước nhập ID để quay lại menu ngay.
        -   Chưa kiểm tra lỗi sớm (Early Validation): Phải nhập xong cả ID ví đích và số tiền rồi mới báo lỗi nếu ID ví nguồn sai hoặc 2 ví trùng nhau. Nên kiểm tra và báo lỗi ngay sau từng bước nhập ID.
        -   Thiếu bước xác nhận (Confirmation): Giao dịch trừ/cộng tiền thực hiện ngay lập tức mà không hỏi lại [Y/N], dễ gây sai sót nếu người dùng gõ nhầm số tiền.

* **['WEEK 5']**
    -   [**Prompt:**] *Phần giao diện của bảng transaction sẽ trông như nào?*
    -   [`AI`]: *Khi hoàn thành, giao diện màn hình Manage Transactions (Edit / Delete) trên console sẽ được bố cục rõ ràng thành 3 phần chính từ trên xuống dưới (khung tiêu đề, menu bộ lọc, bảng danh sách kết quả và menu thao tác):*
        - Bộ lọc tìm kiếm (Filter Menu): Cho phép người dùng hiển thị toàn bộ giao dịch hoặc lọc nhanh theo ví, khoảng ngày, hay danh mục thu/chi trước khi thao tác.
        - Bảng hiển thị kết quả (Transaction Table): Đóng khung 7 cột thẳng hàng (No., Date, Type, Category/Source, Wallet, Amount, Description), trong đó cột No. đánh số thứ tự trực tiếp để người dùng chọn dòng cần xử lý và cột Amount căn lề phải kèm đơn vị tiền tệ.
        - Menu thao tác (Action Menu): Hiển thị ngay bên dưới bảng kết quả để người dùng chọn tiếp [1] Edit (sửa giao dịch theo số thứ tự), [2] Delete (xóa giao dịch), hoặc [0] để quay lại màn hình chính.

        ```Bash
        ┌──────────────────────────────────────────────────────────────────────┐
        │ PERSONAL FINANCE MANAGER  •  MANAGE TRANSACTIONS (EDIT / DELETE)     │
        └──────────────────────────────────────────────────────────────────────┘

        [1] Show All Transactions
        [2] Filter by Wallet
        [3] Filter by Date Range
        [4] Filter by Income Source / Expense Category
        [0] Return to Dashboard
        ------------------------------------------------------------------------
        ▸ Select filter option (0 - 4): 1

        +-----+------------+---------+---------------------+------------------+--------------------+----------------------+

        | No. | Date       | Type    | Category/Source     | Wallet           | Amount             | Description          |
        +-----+------------+---------+---------------------+------------------+--------------------+----------------------+

        | 1   | 16/12/2026 | INCOME  | Monthly Salary      | Physical Cash    |     500,000.00 VND |                      |
        | 2   | 10/12/2026 | INCOME  | Monthly Salary      | Physical Cash    |     300,000.00 VND |                      |
        +-----+------------+---------+---------------------+------------------+--------------------+----------------------+

        [1] Edit a Transaction
        [2] Delete a Transaction
        [0] Return to Dashboard
        ------------------------------------------------------------------------
        ▸ Select action (0 - 2):
        ```
    - [**Prompt:**] *Làm sao để canh lề như trên?*
    - [`AI`]: Để canh lề thẳng hàng tuyệt đối trên console C++ như bảng trên, bạn kết hợp thư viện <iomanip> với 4 quy tắc chính:
        - Khớp độ rộng viền và cột (std::setw): Tổng số dấu - ở đường viền mỗi cột phải bằng đúng setw(N) + 2 (tính cả 2 khoảng trắng đệm hai bên dấu |).
        - Phân chia hướng canh lề: Dùng std::left cho các cột chữ (No., Date, Type, Category, Wallet, Description) và chuyển sang std::right cho cột Amount để thẳng hàng đơn vị.
        - Cắt chuỗi quá dài: Dùng hàm phụ trợ (như fitText) cắt gọn nội dung vượt quá N ký tự (thêm ...) trước khi truyền vào std::setw(N) để không làm vỡ khung bảng.
        - Đặt mã màu ANSI ngoài std::setw: Xuất mã màu ra std::cout trước std::setw và reset màu sau khi in biến xong, tránh việc setw đếm nhầm các ký tự ẩn của mã màu gây lệch cột.

    - [**Prompt:**] *Hàm print của tôi đã viết đúng chưa?*
    - ['AI:'] *Hàm printFilteredTransactionsTable của bạn chạy ổn ở các trường hợp thông thường nhưng vẫn còn 3 điểm dễ gây lỗi hiển thị hoặc thiếu an toàn cần khắc phục:*
        - Chưa xử lý danh sách rỗng (idx.getSize() == 0): Nếu kết quả lọc không có giao dịch nào, hàm vẫn in ra tiêu đề bảng trống trơn mà không có dòng thông báo (ví dụ: "No transactions found"), dễ gây khó hiểu cho người dùng.
        - Thiếu kiểm tra vượt biên mảng (idx[k]): Nếu idx[k] vô tình chứa chỉ số âm hoặc lớn hơn tr.getSize() - 1, dòng tr[idx[k]] sẽ gây lỗi truy cập bộ nhớ (out-of-bounds).
        - Lỗi lệch khung khi dữ liệu có tiếng Việt có dấu (UTF-8): std::setw và fitText đếm theo số byte thay vì số ký tự hiển thị thực tế; nếu Description hoặc tên ví có dấu tiếng Việt (mỗi ký tự chiếm 2–3 byte), cột đó sẽ bị thụt vào và làm lệch các dấu | phía sau.

3.  #### **Week 2: Income & Expense Records**
    - [**Prompt:**] *Kiểm tra xem tôi có bỏ xót lỗi logic nào không?*
    - [`AI:`] *Các hàm trên đã xử lý tốt phần nghiệp vụ chính nhưng vẫn còn 4 lỗi logic tiềm ẩn cần khắc phục:*
        - Ký tự phân cách file trong Description: Nếu người dùng nhập dấu phẩy , (hoặc dấu ngăn cột của file lưu trữ) vào mô tả, quá trình đọc file ở lần chạy sau sẽ bị tách sai cột.
        - Kiểm tra ID quá muộn (Late Validation): Người dùng phải nhập xong đủ 5 trường rồi mới biết SourceID, CategoryID hoặc WalletID không tồn tại, gây mất thao tác nhập lại từ đầu.
        - Thiếu cơ chế hủy (Cancel): Người dùng không thể thoát giữa chừng nếu lỡ chọn nhầm chức năng ghi thu/chi.
        - Nguy cơ trôi lệnh std::getline: Nếu hàm readInt phía trước không dọn ký tự xuống dòng \n trong bộ đệm, lệnh std::getline(std::cin, desc) sẽ bị bỏ qua và nhận chuỗi rỗng.

4.  #### **Week 3: Input Validator**
    - [**Prompt:**] *Làm sao để hàm parseDate có thể dùng được với tháng là chữ, đồng thời thống nhất định dạng?*
    - [`AI`]: *Để hàm parseDate hỗ trợ cả tháng bằng chữ (như Dec, December) lẫn tháng bằng số (12) và đảm bảo dấu phân cách đồng nhất (' ', '/', hoặc '-'), bạn có thể chia quy trình xử lý thành 3 bước chính:*
        -   Tách chuỗi thành 3 cụm dữ liệu (token) và 2 dấu phân cách (seps): Duyệt chuỗi từ trái sang phải, gom liên tiếp các chữ số hoặc chữ cái thành 3 cụm riêng biệt (ngày – tháng – năm) thay vì cắt cứng theo vị trí ký tự. Nhờ đó, cụm tháng có độ dài thay đổi ("5", "Dec", "December") đều được tách trọn vẹn.
        -   Kiểm tra tính đồng nhất của dấu phân cách: Trong lúc duyệt khoảng giữa các cụm, chỉ chấp nhận các ký tự ' ', '/', '-'. Nếu xuất hiện ký tự lạ, có nhiều hơn 1 dấu / hoặc - đứng cạnh nhau (như 12//2026), hoặc hai dấu phân cách không giống nhau (như 12/Dec-2026), hàm sẽ trả về false ngay lập tức.
        -   Chuẩn hóa tháng về số nguyên (1–12): Kiểm tra cụm tháng vừa tách—nếu là chữ số thì chuyển sang int, còn nếu là chữ cái thì chuyển về chữ thường (lowercase) và đối chiếu qua bảng tên tháng viết tắt/đầy đủ, sau đó kiểm tra tính hợp lệ của ngày/tháng/năm trên lịch.

### `4. STATEMENT OF RESPONSIBILITIES`

I hereby confirm that:

1. No confidential, proprietary, or unauthorized personal data was uploaded to public AI platforms.
2. I bear full responsibility for the accuracy, originality, and integrity of the final submitted content, including any potential errors or omissions.
