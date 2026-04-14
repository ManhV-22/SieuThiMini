#include "glut.h" // Hoặc #include <GL/glut.h> tùy vào cách bạn cài đặt
#include <cmath>

// --- Biến toàn cục Camera ---
float camX = 0.0f, camY = 2.0f, camZ = 15.0f;
float angle = 0.0f;
float dirX = 0.0f, dirZ = -1.0f;
// --- Hàm khởi tạo môi trường ---
void init() {
    glClearColor(0.6f, 0.8f, 0.9f, 1.0f); // Màu nền trời xanh nhạt
    glEnable(GL_DEPTH_TEST);              // Bật kiểm tra chiều sâu (phân biệt trước/sau)
}

// --- Hàm vẽ một kệ hàng (Bản nâng cấp có hàng hóa) ---
void drawShelf(float x, float z) {
    glPushMatrix();
    glTranslatef(x, 1.0f, z); // Di chuyển toàn bộ kệ

    // 1. Thân kệ (cột đứng)
    glColor3f(0.4f, 0.2f, 0.0f); // Màu nâu gỗ đậm
    glPushMatrix();
    glScalef(0.5f, 2.0f, 4.0f);
    glutSolidCube(1.0f);
    glPopMatrix();

    // 2. Các tấm ngăn ngang và Hàng hóa
    for (float h = 0.2f; h <= 1.8f; h += 0.5f) {

        // A. Vẽ tấm ngăn
        glColor3f(0.6f, 0.4f, 0.2f); // Màu nâu gỗ nhạt
        glPushMatrix();
        glTranslatef(0.3f, h - 1.0f, 0.0f);
        glScalef(1.0f, 0.05f, 4.0f);
        glutSolidCube(1.0f);
        glPopMatrix();

        // B. Vẽ các hộp hàng hóa trên tấm ngăn này
        // Vòng lặp chạy dọc theo chiều dài kệ (trục Z từ -1.5 đến 1.5)
        for (float pz = -1.5f; pz <= 1.5f; pz += 0.4f) {
            glPushMatrix();

            // Đặt hộp hàng nhô cao hơn ván ngang một chút (+0.15f)
            glTranslatef(0.3f, (h - 1.0f) + 0.15f, pz);

            // Tạo màu sắc thay đổi cho các hộp hàng để trông sinh động hơn
            float colorR = (pz + 1.5f) / 3.0f;
            glColor3f(colorR, 0.7f, 0.9f - colorR);

            // Co giãn khối Cube thành hình hộp chữ nhật nhỏ
            glScalef(0.4f, 0.25f, 0.3f);
            glutSolidCube(1.0f);

            glPopMatrix();
        }
    }
    glPopMatrix();
}
// --- Hàm xử lý góc nhìn 3D (Bắt buộc phải có) ---
void reshape(int w, int h) {
    if (h == 0) h = 1; // Tránh chia cho 0
    float ratio = w * 1.0f / h;

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    // Thiết lập góc nhìn phối cảnh (Góc mở 45 độ, tỷ lệ khung hình, khoảng nhìn gần, khoảng nhìn xa)
    gluPerspective(45.0f, ratio, 0.1f, 100.0f);

    glMatrixMode(GL_MODELVIEW);
}



// --- Hàm điều khiển Camera (W, A, S, D) ---
void keyboard(unsigned char key, int x, int y) {
    float moveSpeed = 0.5f; // Tốc độ bước đi
    float turnSpeed = 0.1f; // Tốc độ xoay đầu

    switch (key) {
    case 'a': case 'A': // Xoay trái
        angle -= turnSpeed;
        dirX = sin(angle);
        dirZ = -cos(angle);
        break;
    case 'd': case 'D': // Xoay phải
        angle += turnSpeed;
        dirX = sin(angle);
        dirZ = -cos(angle);
        break;
    case 'w': case 'W': // Đi tới
        camX += dirX * moveSpeed;
        camZ += dirZ * moveSpeed;
        break;
    case 's': case 'S': // Đi lùi
        camX -= dirX * moveSpeed;
        camZ -= dirZ * moveSpeed;
        break;
    case 27: // Nhấn ESC để thoát chương trình
        exit(0);
        break;
    }

    glutPostRedisplay(); // Bắt buộc gọi: Yêu cầu OpenGL vẽ lại khung hình mới
}

// --- Hàm vẽ kiến trúc bao quanh (Walls & Ceiling) ---
void drawWallsAndCeiling() {
    // 1. Tường sau (Back Wall - Z = -15)
    glColor3f(0.85f, 0.85f, 0.7f); // Màu be nhẹ
    glBegin(GL_QUADS);
    glVertex3f(-10.0f, 0.0f, -15.0f); // Dưới-Trái
    glVertex3f(10.0f, 0.0f, -15.0f);  // Dưới-Phải
    glVertex3f(10.0f, 6.0f, -15.0f);  // Trên-Phải
    glVertex3f(-10.0f, 6.0f, -15.0f); // Trên-Trái
    glEnd();

    // 2. Tường bên trái (Left Wall - X = -10)
    glColor3f(0.85f, 0.85f, 0.7f); // Cùng màu be
    glBegin(GL_QUADS);
    glVertex3f(-10.0f, 0.0f, -15.0f); // Dưới-Sau
    glVertex3f(-10.0f, 0.0f, 15.0f);  // Dưới-Trước
    glVertex3f(-10.0f, 6.0f, 15.0f);  // Trên-Trước
    glVertex3f(-10.0f, 6.0f, -15.0f); // Trên-Sau
    glEnd();

    // 3. Tường bên phải (Right Wall - X = 10)
    glColor3f(0.85f, 0.85f, 0.7f);
    glBegin(GL_QUADS);
    glVertex3f(10.0f, 0.0f, -15.0f); // Dưới-Sau
    glVertex3f(10.0f, 0.0f, 15.0f);  // Dưới-Trước
    glVertex3f(10.0f, 6.0f, 15.0f);  // Trên-Trước
    glVertex3f(10.0f, 6.0f, -15.0f); // Trên-Sau
    glEnd();

    // 4. Trần nhà (Ceiling - Y = 6)
    glColor3f(0.95f, 0.95f, 0.95f); // Màu trắng nhẹ
    glBegin(GL_QUADS);
    glVertex3f(-10.0f, 6.0f, -15.0f); // Sau-Trái
    glVertex3f(10.0f, 6.0f, -15.0f);  // Sau-Phải
    glVertex3f(10.0f, 6.0f, 15.0f);   // Trước-Phải
    glVertex3f(-10.0f, 6.0f, 15.0f);  // Trước-Trái
    glEnd();
}

// --- Hàm vẽ chính ---
void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    // Đặt Camera nhìn vào gốc tọa độ (0,0,0)
    gluLookAt(camX, camY, camZ,
        camX + dirX, camY, camZ + dirZ,
        0.0f, 1.0f, 0.0f);

    // Vẽ mặt sàn lớn
    glColor3f(0.7f, 0.7f, 0.7f); // Màu xám gạch
    glBegin(GL_QUADS);
    glVertex3f(-15.0f, 0.0f, -15.0f);
    glVertex3f(15.0f, 0.0f, -15.0f);
    glVertex3f(15.0f, 0.0f, 15.0f);
    glVertex3f(-15.0f, 0.0f, 15.0f);
    glEnd();

    drawWallsAndCeiling();

    // Vẽ 3 dãy kệ
    drawShelf(-5.0f, 0.0f);
    drawShelf(0.0f, 0.0f);
    drawShelf(5.0f, 0.0f);

    glutSwapBuffers();
}

// --- Hàm Main ---
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Sieu Thi Mini C++ - Phien ban chuan");

    // LƯU Ý: Phải gọi init() ở đây
    init();

    // Đăng ký các hàm callback
    glutDisplayFunc(display);
    glutReshapeFunc(reshape); // LƯU Ý: Đã thêm hàm reshape để xử lý 3D
    glutKeyboardFunc(keyboard);

    glutMainLoop();
    return 0;
}