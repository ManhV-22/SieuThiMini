#include "glut.h" 
#include <cmath>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// ==========================================
// 1. BIẾN TOÀN CỤC
// ==========================================
int windowWidth = 1024, windowHeight = 768;
float camX = 0.0f, camY = 1.7f, camZ = 14.0f;
float dirX = 0.0f, dirY = 0.0f, dirZ = -1.0f;
float yaw = -90.0f, pitch = 0.0f;
bool firstMouse = true, keys[256];

// ==========================================
// 2. HÀM THIẾT LẬP ÁNH SÁNG (GIÚP ĐẸP HƠN)
// ==========================================
void setupLighting() {
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);

    float lightPos[] = { 0.0f, 4.5f, 0.0f, 1.0f };
    // Tăng ambient lên 0.6f hoặc 0.7f để các góc tối sáng rõ hơn
    float ambient[] = { 0.6f, 0.6f, 0.6f, 1.0f };
    float diffuse[] = { 0.8f, 0.8f, 0.8f, 1.0f };

    glLightfv(GL_LIGHT0, GL_POSITION, lightPos);
    glLightfv(GL_LIGHT0, GL_AMBIENT, ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);
}

// ==========================================
// 3. CÁC HÀM VẼ KIẾN TRÚC
// ==========================================
void drawFloor() {
    glDisable(GL_LIGHTING);
    for (int i = -15; i < 15; i++) {
        for (int j = -15; j < 15; j++) {
            // Tạo hiệu ứng vân gỗ xen kẽ màu nâu nhạt và đậm
            if ((i + j) % 2 == 0) glColor3f(0.5f, 0.35f, 0.2f); // Màu gỗ trung tính
            else glColor3f(0.45f, 0.3f, 0.15f);              // Màu gỗ đậm hơn chút

            glBegin(GL_QUADS);
            glVertex3f(i, 0, j); glVertex3f(i + 1, 0, j);
            glVertex3f(i + 1, 0, j + 1); glVertex3f(i, 0, j + 1);
            glEnd();
        }
    }
    glEnable(GL_LIGHTING);
}

void drawCeilingAndWalls() {
    // 1. CHỈNH TRẦN: Dùng màu xám trung tính (không quá trắng, không quá đen)
    glColor3f(0.7f, 0.7f, 0.7f);
    glBegin(GL_QUADS);
    glVertex3f(-15, 5, -15); glVertex3f(15, 5, -15); glVertex3f(15, 5, 15); glVertex3f(-15, 5, 15);
    glEnd();

    // Các tấm đèn trần (Giữ nguyên trắng tinh để tạo độ tương phản)
    glColor3f(1.0f, 1.0f, 1.0f);
    for (float lx = -8; lx <= 8; lx += 8) {
        for (float lz = -10; lz <= 5; lz += 7) {
            glPushMatrix();
            glTranslatef(lx, 4.98f, lz);
            glScalef(3.0f, 0.05f, 1.5f);
            glutSolidCube(1.0f);
            glPopMatrix();
        }
    }

    // 2. VẼ TƯỜNG VÀ CỬA RA VÀO
    glColor3f(0.85f, 0.85f, 0.8f); // Màu tường hơi tối lại một chút cho đỡ chói
    glBegin(GL_QUADS);
    // Tường trái, tường phải, tường sau kệ (Giữ nguyên)
    glVertex3f(-15, 0, -15); glVertex3f(15, 0, -15); glVertex3f(15, 5, -15); glVertex3f(-15, 5, -15);
    glVertex3f(-15, 0, -15); glVertex3f(-15, 0, 15); glVertex3f(-15, 5, 15); glVertex3f(-15, 5, -15);
    glVertex3f(15, 0, -15);  glVertex3f(15, 0, 15);  glVertex3f(15, 5, 15);  glVertex3f(15, 5, -15);
    glEnd();

    // 3. THIẾT KẾ TƯỜNG TRƯỚC CÓ CỬA RA VÀO (Phía sau quầy thu ngân)
    // Tường bên trái cửa
    glBegin(GL_QUADS);
    glVertex3f(-15, 0, 15); glVertex3f(-4, 0, 15); glVertex3f(-4, 5, 15); glVertex3f(-15, 5, 15);
    // Tường bên phải cửa
    glVertex3f(4, 0, 15); glVertex3f(15, 0, 15); glVertex3f(15, 5, 15); glVertex3f(4, 5, 15);
    // Phần tường phía trên cửa
    glVertex3f(-4, 3.5f, 15); glVertex3f(4, 3.5f, 15); glVertex3f(4, 5, 15); glVertex3f(-4, 5, 15);
    glEnd();

    // 4. VẼ KHUNG CỬA KÍNH
    glDisable(GL_LIGHTING); // Tắt đèn để vẽ kính trong suốt hơn
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(0.6f, 0.8f, 1.0f, 0.3f); // Màu xanh kính nhạt
    glBegin(GL_QUADS);
    glVertex3f(-4, 0, 15.01f); glVertex3f(4, 0, 15.01f); glVertex3f(4, 3.5f, 15.01f); glVertex3f(-4, 3.5f, 15.01f);
    glEnd();
    glDisable(GL_BLEND);
    glEnable(GL_LIGHTING);

    // Khung viền cửa màu đen
    glColor3f(0.1f, 0.1f, 0.1f);
    glLineWidth(3.0f);
    glBegin(GL_LINES);
    glVertex3f(-4, 0, 15.02f); glVertex3f(-4, 3.5f, 15.02f);
    glVertex3f(4, 0, 15.02f); glVertex3f(4, 3.5f, 15.02f);
    glVertex3f(-4, 3.5f, 15.02f); glVertex3f(4, 3.5f, 15.02f);
    glVertex3f(0, 0, 15.02f); glVertex3f(0, 3.5f, 15.02f); // Chia đôi cánh cửa
    glEnd();
}
// ==========================================
// 4. VẼ NỘI THẤT CHI TIẾT
// ==========================================
void drawAisleSection(float x, float z) {
    glPushMatrix();
    glTranslatef(x, 0, z);

    // Trụ kệ màu đen Midnight (Giữ nguyên)
    glColor3f(0.1f, 0.1f, 0.1f);
    glPushMatrix(); glTranslatef(0, 1.25f, 0); glScalef(0.1f, 2.5f, 4.2f); glutSolidCube(1.0f); glPopMatrix();

    // Các tầng kệ gỗ
    for (float h = 0.4f; h <= 2.2f; h += 0.55f) {
        glColor3f(0.7f, 0.5f, 0.3f); // Màu gỗ sồi
        glPushMatrix(); glTranslatef(-0.4f, h, 0); glScalef(0.7f, 0.05f, 4.0f); glutSolidCube(1.0f); glPopMatrix();
        glPushMatrix(); glTranslatef(0.4f, h, 0); glScalef(0.7f, 0.05f, 4.0f); glutSolidCube(1.0f); glPopMatrix();

        // LẤP ĐẦY HÀNG HÓA: Tăng mật độ sản phẩm
        for (float pz = -1.8f; pz <= 1.8f; pz += 0.35f) { // Giảm khoảng cách pz để xếp dày hơn

            // --- Hàng hóa bên TRÁI ---
            glPushMatrix();
            glTranslatef(-0.45f, h + 0.16f, pz);
            // Đổi màu ngẫu nhiên dựa trên vị trí để kệ hàng trông đa dạng
            if ((int)((pz + 2) * 10) % 3 == 0) glColor3f(0.8f, 0.1f, 0.1f);      // Đỏ
            else if ((int)((pz + 2) * 10) % 3 == 1) glColor3f(0.1f, 0.5f, 0.2f); // Xanh lá
            else glColor3f(0.1f, 0.3f, 0.8f);                                   // Xanh dương

            glScalef(0.35f, 0.3f, 0.25f); // Chỉnh kích thước hộp cân đối hơn
            glutSolidCube(1.0f);
            glPopMatrix();

            // --- Hàng hóa bên PHẢI ---
            glPushMatrix();
            glTranslatef(0.45f, h + 0.16f, pz);
            // Phối màu khác cho bên phải
            if ((int)((pz + 2) * 10) % 2 == 0) glColor3f(0.9f, 0.7f, 0.1f);      // Vàng
            else glColor3f(0.5f, 0.2f, 0.7f);                                   // Tím

            glScalef(0.35f, 0.3f, 0.25f);
            glutSolidCube(1.0f);
            glPopMatrix();
        }
    }
    glPopMatrix();
}

void drawRefrigerator() {
    // 1. Thân tủ: Đổi từ xám nhạt sang màu xám thép đậm (Steel Gray)
    // Giúp tủ nhìn cứng cáp và không bị lóa khi đèn chiếu vào
    glColor3f(0.4f, 0.4f, 0.45f);
    glPushMatrix();
    glTranslatef(0.0f, 1.8f, 0.0f);
    glScalef(2.0f, 3.6f, 1.2f);
    glutSolidCube(1.0f);
    glPopMatrix();

    // 2. Cửa kính: Đổi sang màu xanh biển đậm hơn và giữ độ trong suốt
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(0.2f, 0.5f, 0.7f, 0.6f); // Xanh biển đậm, alpha 0.6
    glPushMatrix();
    glTranslatef(0.0f, 1.8f, 0.61f);
    glScalef(1.8f, 3.2f, 0.05f);
    glutSolidCube(1.0f);
    glPopMatrix();
    glDisable(GL_BLEND);

    // 3. Tay nắm: Đổi sang màu đen nhám (Matte Black)
    glColor3f(0.05f, 0.05f, 0.05f);
    glPushMatrix();
    glTranslatef(0.75f, 1.8f, 0.65f);
    glScalef(0.06f, 0.8f, 0.06f);
    glutSolidCube(1.0f);
    glPopMatrix();

    // 4. Thêm viền tủ (Tùy chọn): Giúp tủ có hình khối rõ nét hơn
    glColor3f(0.1f, 0.1f, 0.1f);
    glPushMatrix();
    glTranslatef(0.0f, 1.8f, 0.0f);
    glScalef(2.01f, 3.61f, 1.21f);
    glutWireCube(1.0f);
    glPopMatrix();
}

void drawChestFreezer() {
    // Thân tủ: Màu xám xanh công nghiệp
    glColor3f(0.3f, 0.4f, 0.5f);
    glPushMatrix(); glTranslatef(0.0f, 0.5f, 0.0f); glScalef(2.2f, 1.0f, 1.3f); glutSolidCube(1.0f); glPopMatrix();

    // Mặt trên/Viền: Màu xám bạc
    glColor3f(0.7f, 0.7f, 0.7f);
    glPushMatrix(); glTranslatef(0.0f, 1.0f, 0.0f); glScalef(2.25f, 0.05f, 1.35f); glutSolidCube(1.0f); glPopMatrix();

    // Mặt kính trượt: Xanh kính đậm hơn
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(0.4f, 0.7f, 0.9f, 0.5f);
    glPushMatrix(); glTranslatef(0.0f, 1.02f, 0.0f); glScalef(2.0f, 0.02f, 1.1f); glutSolidCube(1.0f); glPopMatrix();
    glDisable(GL_BLEND);

    // Viền nhựa bảo vệ: Đen đậm để định hình khối
    glColor3f(0.1f, 0.1f, 0.1f);
    glPushMatrix(); glTranslatef(0.0f, 1.01f, 0.0f); glScalef(2.22f, 0.06f, 1.32f); glutWireCube(1.0f); glPopMatrix();
}

void drawCashierCounter() {
    glPushMatrix();
    glTranslatef(0.0f, 0.5f, 10.0f);
    // Bàn thu ngân màu gỗ sồi
    glColor3f(0.6f, 0.4f, 0.2f);
    glPushMatrix(); glScalef(5.0f, 1.0f, 1.8f); glutSolidCube(1.0f); glPopMatrix();
    // Máy tính tiền đen
    glColor3f(0.1f, 0.1f, 0.1f);
    glPushMatrix(); glTranslatef(-1.0f, 0.7f, 0.0f); glScalef(0.8f, 0.4f, 0.6f); glutSolidCube(1.0f);
    glTranslatef(0, 0.5f, -0.2f); glScalef(0.7f, 0.8f, 0.1f); glutSolidCube(1.0f); glPopMatrix();
    glPopMatrix();
}

// ==========================================
// 5. CÁC HÀM HỆ THỐNG
// ==========================================
void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    gluLookAt(camX, camY, camZ, camX + dirX, camY + dirY, camZ + dirZ, 0, 1, 0);

    drawFloor();
    drawCeilingAndWalls();

    // Bố trí 3 dãy kệ giữa
    for (float ix = -5.0f; ix <= 5.0f; ix += 5.0f) {
        for (float iz = -6.0f; iz <= 2.0f; iz += 4.0f) {
            drawAisleSection(ix, iz);
        }
    }

    // Tủ lạnh bên trái
    for (float z = -12.0f; z <= 4.0f; z += 2.5f) {
        glPushMatrix(); glTranslatef(-14.2f, 0, z); glRotatef(90, 0, 1, 0); drawRefrigerator(); glPopMatrix();
    }

    // Tủ đông bên phải
    for (float z = -12.0f; z <= 4.0f; z += 2.8f) {
        glPushMatrix(); glTranslatef(14.0f, 0, z); glRotatef(-90, 0, 1, 0); drawChestFreezer(); glPopMatrix();
    }

    drawCashierCounter();
    glutSwapBuffers();
}

void update() {
    float s = 0.15f;
    float rx = -dirZ, rz = dirX; // Vector sang phải
    if (keys['w']) { camX += dirX * s; camZ += dirZ * s; }
    if (keys['s']) { camX -= dirX * s; camZ -= dirZ * s; }
    if (keys['a']) { camX -= rx * s; camZ -= rz * s; }
    if (keys['d']) { camX += rx * s; camZ += rz * s; }
    camY = 1.7f; // Giữ độ cao mắt người
    glutPostRedisplay();
}

void mouseMove(int x, int y) {
    if (firstMouse) { glutWarpPointer(windowWidth / 2, windowHeight / 2); firstMouse = false; return; }
    yaw += (x - windowWidth / 2) * 0.2f; pitch += (windowHeight / 2 - y) * 0.2f;
    if (pitch > 89.0f) pitch = 89.0f; if (pitch < -89.0f) pitch = -89.0f;
    glutWarpPointer(windowWidth / 2, windowHeight / 2);
    float ry = yaw * 3.14159 / 180.0, rp = pitch * 3.14159 / 180.0;
    dirX = cos(ry) * cos(rp); dirY = sin(rp); dirZ = sin(ry) * cos(rp);
}

void reshape(int w, int h) {
    windowWidth = w; windowHeight = h;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION); glLoadIdentity();
    gluPerspective(60.0, (float)w / h, 0.1, 100.0);
    glMatrixMode(GL_MODELVIEW);
}

void keyDown(unsigned char k, int x, int y) { keys[k] = true; if (k == 27) exit(0); }
void keyUp(unsigned char k, int x, int y) { keys[k] = false; }

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(windowWidth, windowHeight);
    glutCreateWindow("Sieu Thi Mini - Sach Dep & Hien Dai");

    glEnable(GL_DEPTH_TEST);
    setupLighting();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutIdleFunc(update);
    glutKeyboardFunc(keyDown);
    glutKeyboardUpFunc(keyUp);
    glutPassiveMotionFunc(mouseMove);
    glutSetCursor(GLUT_CURSOR_NONE);

    glutMainLoop();
    return 0;
}