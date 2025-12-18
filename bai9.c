#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Định nghĩa cấu trúc Student để lưu thông tin sinh viên
struct Student {
    int id;              // Mã số sinh viên
    char name[50];       // Tên sinh viên
    int age;             // Tuổi
    float score;         // Điểm số
};

/**
 * Hàm thêm sinh viên mới vào danh sách
 * 
 * CHỨC NĂNG:
 * - Thêm một sinh viên mới vào cuối danh sách sinh viên
 * - Kiểm tra ID trùng lặp trước khi thêm
 * - Cập nhật số lượng sinh viên sau khi thêm thành công
 * 
 * XỬ LÝ CÁC TRƯỜNG HỢP:
 * - ID trùng lặp: Báo lỗi và không thêm sinh viên
 * - Danh sách đầy: Báo lỗi và không thêm sinh viên
 * - Thêm thành công: Cập nhật số lượng sinh viên
 * 
 * @param students Mảng chứa danh sách sinh viên
 * @param n Con trỏ đến số lượng sinh viên hiện tại (sẽ được cập nhật sau khi thêm)
 * @param maxSize Kích thước tối đa của mảng
 * @param id Mã số sinh viên cần thêm
 * @param name Tên sinh viên cần thêm
 * @param age Tuổi sinh viên cần thêm
 * @param score Điểm số sinh viên cần thêm
 * @return 1 nếu thêm thành công, 0 nếu thất bại (ID trùng hoặc danh sách đầy)
 */
int addStudent(struct Student students[], int *n, int maxSize, int id, const char *name, int age, float score) {
    // Kiểm tra danh sách đã đầy chưa
    if (*n >= maxSize) {
        printf("Loi: Danh sach da day! Khong the them sinh vien.\n");
        return 0;
    }
    
    // Kiểm tra ID trùng lặp
    for (int i = 0; i < *n; i++) {
        if (students[i].id == id) {
            printf("Loi: ID %d da ton tai! Khong the them sinh vien trung ID.\n", id);
            return 0;
        }
    }
    
    // Thêm sinh viên mới vào cuối danh sách
    students[*n].id = id;
    strcpy(students[*n].name, name);
    students[*n].age = age;
    students[*n].score = score;
    
    // Tăng số lượng sinh viên
    (*n)++;
    
    printf("Da them sinh vien: %d %s %d %.1f\n", id, name, age, score);
    return 1;
}

/**
 * Hàm xóa sinh viên theo ID khỏi danh sách
 * 
 * CHỨC NĂNG:
 * - Tìm sinh viên có ID trùng khớp trong danh sách
 * - Xóa sinh viên đó khỏi danh sách bằng cách dịch chuyển các phần tử phía sau lên
 * - Cập nhật số lượng sinh viên sau khi xóa thành công
 * 
 * XỬ LÝ CÁC TRƯỜNG HỢP:
 * - ID không tồn tại: Báo lỗi và không xóa gì
 * - ID tồn tại: Xóa sinh viên và cập nhật danh sách
 * - Danh sách rỗng: Báo lỗi và không xóa gì
 * 
 * @param students Mảng chứa danh sách sinh viên
 * @param n Con trỏ đến số lượng sinh viên hiện tại (sẽ được cập nhật sau khi xóa)
 * @param id Mã số sinh viên cần xóa
 * @return 1 nếu xóa thành công, 0 nếu thất bại (ID không tồn tại hoặc danh sách rỗng)
 */
int deleteStudentById(struct Student students[], int *n, int id) {
    // Kiểm tra danh sách rỗng
    if (*n == 0) {
        printf("Loi: Danh sach rong! Khong co sinh vien nao de xoa.\n");
        return 0;
    }
    
    // Tìm vị trí sinh viên có ID trùng khớp
    int foundIndex = -1;
    for (int i = 0; i < *n; i++) {
        if (students[i].id == id) {
            foundIndex = i;
            break;
        }
    }
    
    // Kiểm tra ID có tồn tại không
    if (foundIndex == -1) {
        printf("Loi: ID %d khong ton tai! Khong the xoa sinh vien khong co trong danh sach.\n", id);
        return 0;
    }
    
    // Xóa sinh viên bằng cách dịch chuyển các phần tử phía sau lên
    printf("Da xoa sinh vien: %d %s %d %.1f\n", 
           students[foundIndex].id, 
           students[foundIndex].name, 
           students[foundIndex].age, 
           students[foundIndex].score);
    
    // Dịch chuyển các phần tử từ vị trí foundIndex + 1 lên một vị trí
    for (int i = foundIndex; i < *n - 1; i++) {
        students[i] = students[i + 1];
    }
    
    // Giảm số lượng sinh viên
    (*n)--;
    
    return 1;
}

/**
 * Hàm đọc danh sách sinh viên từ file
 */
int readStudentsFromFile(struct Student students[], const char* filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Khong the mo file %s\n", filename);
        return 0;
    }
    
    int count = 0;
    char line[200];
    
    while (fgets(line, sizeof(line), file) != NULL) {
        if (line[0] == '\n' || line[0] == '\0') continue;
        
        int parsed = sscanf(line, "%d %s %d %f", 
                           &students[count].id,
                           students[count].name,
                           &students[count].age,
                           &students[count].score);
        
        if (parsed == 4) {
            count++;
            if (count >= 100) break;
        }
    }
    
    fclose(file);
    return count;
}

/**
 * Hàm hiển thị danh sách sinh viên
 */
void displayStudents(struct Student students[], int n) {
    printf("Danh sach sau khi chinh sua:\n");
    if (n == 0) {
        printf("Danh sach rong!\n");
        return;
    }
    
    for (int i = 0; i < n; i++) {
        printf("%d %s %d %.1f\n", 
               students[i].id,
               students[i].name,
               students[i].age,
               students[i].score);
    }
}

/**
 * TEST CASE 1: Thêm sinh viên trùng ID
 * 
 * Mục đích: Kiểm tra hàm addStudent có phát hiện và từ chối thêm sinh viên trùng ID không
 * 
 * Kịch bản:
 * - Danh sách ban đầu có sinh viên ID = 1
 * - Thử thêm sinh viên mới với ID = 1
 * - Kỳ vọng: Hàm trả về 0 và báo lỗi "ID đã tồn tại"
 */
void testCaseAddDuplicateID() {
    printf("\n=== TEST CASE 1: THEM SINH VIEN TRUNG ID ===\n");
    
    struct Student students[100];
    int n = 3;
    
    // Khởi tạo danh sách ban đầu
    students[0].id = 1;
    strcpy(students[0].name, "An");
    students[0].age = 20;
    students[0].score = 8.0;
    
    students[1].id = 2;
    strcpy(students[1].name, "Binh");
    students[1].age = 21;
    students[1].score = 7.5;
    
    students[2].id = 3;
    strcpy(students[2].name, "Chi");
    students[2].age = 19;
    students[2].score = 9.0;
    
    printf("Danh sach ban dau:\n");
    displayStudents(students, n);
    
    printf("\nThu them sinh vien voi ID = 1 (trung ID):\n");
    int result = addStudent(students, &n, 100, 1, "Dung", 22, 6.5);
    
    if (result == 0) {
        printf("TEST PASSED: Ham da tu choi them sinh vien trung ID.\n");
    } else {
        printf("TEST FAILED: Ham khong phat hien ID trung lap!\n");
    }
    
    printf("\nDanh sach sau khi thu them:\n");
    displayStudents(students, n);
}

/**
 * TEST CASE 2: Xóa sinh viên không tồn tại
 * 
 * Mục đích: Kiểm tra hàm deleteStudentById có phát hiện và từ chối xóa sinh viên không tồn tại không
 * 
 * Kịch bản:
 * - Danh sách ban đầu có các sinh viên ID = 1, 2, 3
 * - Thử xóa sinh viên với ID = 5 (không tồn tại)
 * - Kỳ vọng: Hàm trả về 0 và báo lỗi "ID không tồn tại"
 */
void testCaseDeleteNonExistentID() {
    printf("\n=== TEST CASE 2: XOA SINH VIEN KHONG TON TAI ===\n");
    
    struct Student students[100];
    int n = 3;
    
    // Khởi tạo danh sách ban đầu
    students[0].id = 1;
    strcpy(students[0].name, "An");
    students[0].age = 20;
    students[0].score = 8.0;
    
    students[1].id = 2;
    strcpy(students[1].name, "Binh");
    students[1].age = 21;
    students[1].score = 7.5;
    
    students[2].id = 3;
    strcpy(students[2].name, "Chi");
    students[2].age = 19;
    students[2].score = 9.0;
    
    printf("Danh sach ban dau:\n");
    displayStudents(students, n);
    
    printf("\nThu xoa sinh vien voi ID = 5 (khong ton tai):\n");
    int result = deleteStudentById(students, &n, 5);
    
    if (result == 0) {
        printf("TEST PASSED: Ham da tu choi xoa sinh vien khong ton tai.\n");
    } else {
        printf("TEST FAILED: Ham khong phat hien ID khong ton tai!\n");
    }
    
    printf("\nDanh sach sau khi thu xoa:\n");
    displayStudents(students, n);
}

/**
 * TEST CASE 3: Thêm và xóa thành công
 * 
 * Mục đích: Kiểm tra các hàm hoạt động đúng trong trường hợp bình thường
 */
void testCaseAddAndDeleteSuccess() {
    printf("\n=== TEST CASE 3: THEM VA XOA THANH CONG ===\n");
    
    struct Student students[100];
    int n = 3;
    
    // Khởi tạo danh sách ban đầu
    students[0].id = 1;
    strcpy(students[0].name, "An");
    students[0].age = 20;
    students[0].score = 8.0;
    
    students[1].id = 2;
    strcpy(students[1].name, "Binh");
    students[1].age = 21;
    students[1].score = 7.5;
    
    students[2].id = 3;
    strcpy(students[2].name, "Chi");
    students[2].age = 19;
    students[2].score = 9.0;
    
    printf("Danh sach ban dau:\n");
    displayStudents(students, n);
    
    // Thêm sinh viên mới
    printf("\nThem sinh vien ID = 4:\n");
    addStudent(students, &n, 100, 4, "Dung", 22, 6.5);
    
    // Xóa sinh viên ID = 2
    printf("\nXoa sinh vien ID = 2:\n");
    deleteStudentById(students, &n, 2);
    
    printf("\nDanh sach cuoi cung:\n");
    displayStudents(students, n);
}

int main() {
    struct Student students[100];
    int n = 0;
    char command[100];
    
    // Đọc danh sách ban đầu từ file (nếu có)
    n = readStudentsFromFile(students, "students.txt");
    
    if (n > 0) {
        printf("=== DOC TU FILE students.txt ===\n");
        displayStudents(students, n);
    } else {
        // Khởi tạo danh sách mẫu nếu không đọc được từ file
        printf("=== KHOI TAO DANH SACH MAU ===\n");
        students[0].id = 1;
        strcpy(students[0].name, "An");
        students[0].age = 20;
        students[0].score = 8.0;
        
        students[1].id = 2;
        strcpy(students[1].name, "Binh");
        students[1].age = 21;
        students[1].score = 7.5;
        
        students[2].id = 3;
        strcpy(students[2].name, "Chi");
        students[2].age = 19;
        students[2].score = 9.0;
        
        n = 3;
        displayStudents(students, n);
    }
    
    // Xử lý các lệnh từ người dùng
    printf("\n=== NHAP LENH (Thêm: <id> <ten> <tuoi> <diem> hoac Xoa: <id>) ===\n");
    printf("Vi du: Thêm: 4 Dung 22 6.5 hoac Xoa: 2\n");
    printf("Nhap 'quit' de thoat\n\n");
    
    while (1) {
        printf("Nhap lenh: ");
        if (fgets(command, sizeof(command), stdin) == NULL) break;
        
        // Loại bỏ ký tự xuống dòng
        size_t len = strlen(command);
        if (len > 0 && command[len - 1] == '\n') {
            command[len - 1] = '\0';
        }
        
        if (strcmp(command, "quit") == 0) break;
        
        // Xử lý lệnh "Thêm:"
        if (strncmp(command, "Thêm:", 5) == 0 || strncmp(command, "Them:", 5) == 0) {
            int id;
            char name[50];
            int age;
            float score;
            
            if (sscanf(command + 5, "%d %s %d %f", &id, name, &age, &score) == 4) {
                addStudent(students, &n, 100, id, name, age, score);
            } else {
                printf("Loi: Dinh dang khong dung! Vi du: Thêm: 4 Dung 22 6.5\n");
            }
        }
        // Xử lý lệnh "Xóa:"
        else if (strncmp(command, "Xóa:", 4) == 0 || strncmp(command, "Xoa:", 4) == 0) {
            int id;
            if (sscanf(command + 4, "%d", &id) == 1) {
                deleteStudentById(students, &n, id);
            } else {
                printf("Loi: Dinh dang khong dung! Vi du: Xóa: 2\n");
            }
        }
        else {
            printf("Loi: Lenh khong hop le! Su dung 'Thêm:' hoac 'Xóa:'\n");
        }
        
        printf("\n");
        displayStudents(students, n);
        printf("\n");
    }
    
    // Chạy các test case
    testCaseAddDuplicateID();
    testCaseDeleteNonExistentID();
    testCaseAddAndDeleteSuccess();
    
    return 0;
}

