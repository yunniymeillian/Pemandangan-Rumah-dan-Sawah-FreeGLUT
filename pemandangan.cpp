#include <GL/glut.h>
#include <cmath>

// =========================
// VARIABEL GLOBAL
// =========================
float sunAngle = 0.0f;
float moonAngle = 0.0f;
float cloudOffset = 0.0f; // TAMBAH INI
bool isDayTime = true;

struct Color {
    float r, g, b;
};

Color topColor, bottomColor;

// =========================
// FUNGSI BANTU
// =========================
void drawCircle(float cx, float cy, float r, int segments) {
    glBegin(GL_POLYGON);
    for (int i = 0; i < segments; i++) {
        float theta = 2.0f * 3.1415926f * float(i) / float(segments);
        float x = r * cosf(theta);
        float y = r * sinf(theta);
        glVertex2f(cx + x, cy + y);
    }
    glEnd();
}

// =========================
// LANGIT
// =========================
void updateSkyColor() {
    if (isDayTime) {
        if (sunAngle < 0.8f) {
            topColor = {0.4f, 0.5f, 0.8f};
            bottomColor = {1.0f, 0.5f, 0.3f};
        }
        else if (sunAngle < 2.3f) {
            topColor = {0.2f, 0.65f, 1.0f};
            bottomColor = {0.75f, 0.9f, 1.0f};
        }
        else {
            topColor = {0.25f, 0.2f, 0.5f};
            bottomColor = {0.95f, 0.4f, 0.2f};
        }
    }
    else {
        topColor = {0.02f, 0.02f, 0.12f};
        bottomColor = {0.08f, 0.08f, 0.2f};
    }

    glBegin(GL_QUADS);

    glColor3f(bottomColor.r, bottomColor.g, bottomColor.b);
    glVertex2f(-1.0f, -0.1f);
    glVertex2f(1.0f, -0.1f);

    glColor3f(topColor.r, topColor.g, topColor.b);
    glVertex2f(1.0f, 1.0f);
    glVertex2f(-1.0f, 1.0f);

    glEnd();
}

// =========================
// BINTANG
// =========================
void drawStars() {
    if (!isDayTime) {
        glColor3f(1.0f, 1.0f, 1.0f);

        glPointSize(2.5f);

        glBegin(GL_POINTS);

        glVertex2f(-0.9f, 0.8f);
        glVertex2f(-0.7f, 0.9f);
        glVertex2f(-0.5f, 0.7f);
        glVertex2f(-0.2f, 0.85f);
        glVertex2f(0.1f, 0.75f);
        glVertex2f(0.4f, 0.88f);
        glVertex2f(0.7f, 0.8f);
        glVertex2f(0.9f, 0.92f);

        glEnd();
    }
}

// =========================
// MATAHARI & BULAN
// =========================
void drawCelestialBodies() {

    if (isDayTime) {

        float x = -1.4f * cosf(sunAngle);
        float y = -0.1f + 0.9f * sinf(sunAngle);

        glColor3f(1.0f, 0.9f, 0.0f);
        drawCircle(x, y, 0.08f, 40);
    }
    else {

        float x = -1.4f * cosf(moonAngle);
        float y = -0.1f + 0.9f * sinf(moonAngle);

        glColor3f(0.95f, 0.95f, 0.85f);
        drawCircle(x, y, 0.07f, 40);

        glColor3f(bottomColor.r, bottomColor.g, bottomColor.b);
        drawCircle(x + 0.025f, y + 0.01f, 0.06f, 40);
    }
}

// =========================
// GUNUNG
// =========================
void drawMountains() {

    glColor3f(0.35f, 0.25f, 0.18f);

    glBegin(GL_POLYGON);

    glVertex2f(-1.2f, -0.1f);
    glVertex2f(-0.9f, 0.35f);
    glVertex2f(-0.65f, 0.6f);
    glVertex2f(-0.35f, 0.45f);
    glVertex2f(0.1f, -0.1f);

    glEnd();

    glColor3f(0.4f, 0.28f, 0.2f);

    glBegin(GL_POLYGON);

    glVertex2f(-0.2f, -0.1f);
    glVertex2f(0.15f, 0.4f);
    glVertex2f(0.45f, 0.58f);
    glVertex2f(0.7f, 0.42f);
    glVertex2f(1.2f, -0.1f);

    glEnd();
}

// =========================
// AWAN
// =========================
void drawCloud(float x, float y, float scale) {

    if(isDayTime){

        x += cloudOffset; // awan bergerak

        glColor3f(1.0f,1.0f,1.0f);

        drawCircle(x, y, 0.05f*scale, 30);
        drawCircle(x+0.05f*scale, y+0.02f*scale, 0.04f*scale, 30);
        drawCircle(x+0.1f*scale, y, 0.05f*scale, 30);
        drawCircle(x+0.05f*scale, y-0.02f*scale, 0.04f*scale, 30);
    }
}

// =========================
// TANAH
// =========================
void drawGround() {

    glColor3f(0.15f, 0.7f, 0.2f);

    glBegin(GL_QUADS);

    glVertex2f(-1.0f, -1.0f);
    glVertex2f(1.0f, -1.0f);
    glVertex2f(1.0f, -0.1f);
    glVertex2f(-1.0f, -0.1f);

    glEnd();
}

// =========================
// SUNGAI
// =========================
void drawRiver() {
    // Warna dasar air sungai biru cerah
    glColor3f(0.0f, 0.55f, 1.0f); 

    glBegin(GL_POLYGON);
        // Diurutke muter searah jarum jam supados mboten tabrakan geometri
        glVertex2f(-0.15f, -0.1f);  // 1. Atas kiri
        glVertex2f(0.15f, -0.1f);   // 2. Atas kanan
        glVertex2f(0.35f, -0.5f);   // 3. Tengah kanan (meliuk)
        glVertex2f(0.65f, -1.0f);   // 4. Bawah kanan (melebar)
        glVertex2f(0.15f, -1.0f);   // 5. Bawah kiri
        glVertex2f(0.05f, -0.5f);   // 6. Tengah kiri
    glEnd();

    // Efek aliran/highlight air di dalam sungai
    glColor3f(0.8f, 0.95f, 1.0f);
    glLineWidth(2.0f);
    glBegin(GL_LINES);
        // Garis aliran 1 (Sisi kiri sungai)
        glVertex2f(-0.02f, -0.2f);  glVertex2f(0.18f, -0.5f);
        glVertex2f(0.18f, -0.5f);   glVertex2f(0.32f, -0.9f);
        
        // Garis aliran 2 (Sisi kanan sungai)
        glVertex2f(0.08f, -0.25f);  glVertex2f(0.26f, -0.55f);
        glVertex2f(0.26f, -0.55f);  glVertex2f(0.48f, -0.95f);
    glEnd();
}

// =========================
// JEMBATAN
// =========================
void drawBridge() {

    glColor3f(0.55f,0.35f,0.16f);

    glBegin(GL_QUADS);

        glVertex2f(-0.10f,-0.33f); // kiri atas
        glVertex2f(0.28f,-0.30f);  // kanan atas
        glVertex2f(0.28f,-0.36f);  // kanan bawah
        glVertex2f(-0.10f,-0.39f); // kiri bawah

    glEnd();


    // ===== papan kayu =====
    glColor3f(0.35f,0.2f,0.1f);

        glLineWidth(2);

        glBegin(GL_LINES);

        for(float x=-0.08f; x<=0.25f; x+=0.03f){

            float y=-0.33f+(x+0.08f)*0.08f;

            glVertex2f(x,y);
            glVertex2f(x,y-0.06f);
        }

        glEnd();


    // ===== tiang =====
    glColor3f(0.28f,0.16f,0.07f);

    // kiri
    glBegin(GL_QUADS);

        glVertex2f(-0.01f,-0.38f);
        glVertex2f(0.03f,-0.38f);
        glVertex2f(0.03f,-0.58f);
        glVertex2f(-0.01f,-0.58f);

    glEnd();

    // kanan
    glBegin(GL_QUADS);

        glVertex2f(0.22f,-0.36f);
        glVertex2f(0.26f,-0.36f);
        glVertex2f(0.26f,-0.58f);
        glVertex2f(0.22f,-0.58f);

    glEnd();


    // ===== PAGAR =====

    glColor3f(0.25f,0.15f,0.08f);
    glLineWidth(3);

    glBegin(GL_LINES);

    // tiang pagar (lebih kiri + turun nempel papan)

        glVertex2f(-0.10f,-0.33f);
        glVertex2f(-0.10f,-0.20f);

        glVertex2f(0.02f,-0.32f);
        glVertex2f(0.02f,-0.18f);

        glVertex2f(0.14f,-0.31f);
        glVertex2f(0.14f,-0.18f);

        glVertex2f(0.28f,-0.30f);
        glVertex2f(0.28f,-0.20f);


    // pegangan atas

        glVertex2f(-0.10f,-0.20f);
        glVertex2f(0.02f,-0.18f);

        glVertex2f(0.02f,-0.18f);
        glVertex2f(0.14f,-0.18f);

        glVertex2f(0.14f,-0.18f);
        glVertex2f(0.28f,-0.20f);

    glEnd();
    }

// =========================
// PADI
// =========================
void drawPaddySprout(float x, float y) {
    glColor3f(0.65f, 0.85f, 0.1f); 
    glLineWidth(2.5f);

    glBegin(GL_LINES);
        // Daun tengah
        glVertex2f(x, y);          glVertex2f(x, y + 0.04f);
        // Daun kiri
        glVertex2f(x, y);          glVertex2f(x - 0.015f, y + 0.035f);
        // Daun kanan
        glVertex2f(x, y);          glVertex2f(x + 0.015f, y + 0.035f);
    glEnd();
}

// =========================
// SAWAH
// =========================
void drawPaddyField() {
    // 1. Rumput dasar sawah (Urutan vertex runtut ngetutke lekukan sungai kanan)
    glColor3f(0.15f, 0.78f, 0.25f);
    glBegin(GL_POLYGON);
        glVertex2f(0.15f, -0.1f);   // 1. Batas atas kanan sungai
        glVertex2f(1.0f, -0.1f);    // 2. Pojok kanan atas tanah
        glVertex2f(1.0f, -1.0f);    // 3. Pojok kanan bawah layar
        glVertex2f(0.65f, -1.0f);   // 4. Batas bawah kanan sungai
        glVertex2f(0.35f, -0.5f);   // 5. Pas siku lekukan sungai tengah
    glEnd();

    // 2. Petakan sawah (Garis cokelat pematang)
    glColor3f(0.65f, 0.45f, 0.3f); 
    glLineWidth(5.0f);             

    glBegin(GL_LINES);
        // --- Garis Horizontal (Melintang) - PAKAI KODE BARUMU ---
        // Baris 1 (Atas)
        glVertex2f(0.27f, -0.32f);  glVertex2f(1.0f, -0.32f);
        
        // Baris 2 (Tengah) - Pas di luar siku lekukan sungai
        glVertex2f(0.38f, -0.55f);  glVertex2f(1.0f, -0.55f);
        
        // Baris 3 (Bawah) - Berhenti pas sebelum air sungai melebar di bawah
        glVertex2f(0.53f, -0.78f);  glVertex2f(1.0f, -0.78f);


        // --- Garis Vertikal (Miring Nengen, Ukuran Petak Konstan) ---
        glVertex2f(0.40f, -0.1f);   glVertex2f(0.65f, -1.0f); // Pematang 1
        glVertex2f(0.60f, -0.1f);   glVertex2f(0.85f, -1.0f); // Pematang 2
        glVertex2f(0.80f, -0.1f);   glVertex2f(1.05f, -1.0f); // Pematang 3
        glVertex2f(1.00f, -0.1f);   glVertex2f(1.25f, -1.0f); // Pematang 4
    glEnd();

    // 3. Menanam tanaman padi di setiap petak (Biar tidak sepi)
    // --- Petak Baris Atas ---
    drawPaddySprout(0.48f, -0.25f);   drawPaddySprout(0.58f, -0.25f);
    drawPaddySprout(0.68f, -0.25f);   drawPaddySprout(0.78f, -0.25f);
    drawPaddySprout(0.88f, -0.25f);   drawPaddySprout(0.95f, -0.25f);

    // --- Petak Baris Tengah ---
    drawPaddySprout(0.48f, -0.48f);   drawPaddySprout(0.58f, -0.48f);
    drawPaddySprout(0.68f, -0.48f);   drawPaddySprout(0.78f, -0.48f);
    drawPaddySprout(0.88f, -0.48f);   drawPaddySprout(0.96f, -0.48f);

    // --- Petak Baris Bawah ---
    drawPaddySprout(0.68f, -0.70f);   drawPaddySprout(0.76f, -0.70f);
    drawPaddySprout(0.84f, -0.70f);   drawPaddySprout(0.92f, -0.70f);

    // --- Petak Baris Paling Bawah ---
    drawPaddySprout(0.78f, -0.92f);   drawPaddySprout(0.88f, -0.92f);
    drawPaddySprout(0.96f, -0.92f);
}

// =========================
// JALAN
// =========================
void drawRoad() {

    // Jalan pas tengah pintu
    glColor3f(0.45f, 0.35f, 0.22f);

    glBegin(GL_POLYGON);

    glVertex2f(-0.53f, -0.4f); // kiri atas
    glVertex2f(-0.43f, -0.4f); // kanan atas

    glVertex2f(-0.25f, -1.0f); // kanan bawah
    glVertex2f(-0.7f, -1.0f);  // kiri bawah

    glEnd();
}

// =========================
// RUMAH REALISTIS
// =========================
void drawHouse() {

    // Bayangan
    glColor3f(0.45f, 0.35f, 0.28f);

    glBegin(GL_QUADS);

    glVertex2f(-0.82f, -0.42f);
    glVertex2f(-0.18f, -0.42f);
    glVertex2f(-0.18f, 0.12f);
    glVertex2f(-0.82f, 0.12f);

    glEnd();

    // Dinding
    glColor3f(0.72f, 0.6f, 0.48f);

    glBegin(GL_QUADS);

    glVertex2f(-0.8f, -0.4f);
    glVertex2f(-0.2f, -0.4f);
    glVertex2f(-0.2f, 0.1f);
    glVertex2f(-0.8f, 0.1f);

    glEnd();

    // Atap
    glColor3f(0.42f, 0.12f, 0.08f);

    glBegin(GL_TRIANGLES);

    glVertex2f(-0.87f, 0.1f);
    glVertex2f(-0.5f, 0.38f);
    glVertex2f(-0.13f, 0.1f);

    glEnd();

    // Pintu
    glColor3f(0.32f, 0.18f, 0.08f);

    glBegin(GL_QUADS);

    glVertex2f(-0.56f, -0.4f);
    glVertex2f(-0.4f, -0.4f);
    glVertex2f(-0.4f, -0.08f);
    glVertex2f(-0.56f, -0.08f);

    glEnd();

    // Kenop
    glColor3f(1.0f, 0.85f, 0.2f);
    drawCircle(-0.54f, -0.23f, 0.008f, 20);

    // Jendela nyala pas wengi
    if (!isDayTime)
        glColor3f(1.0f, 0.85f, 0.3f);
    else
        glColor3f(0.55f, 0.82f, 1.0f);

    // Jendela kiri
    glBegin(GL_QUADS);

    glVertex2f(-0.75f, -0.15f);
    glVertex2f(-0.62f, -0.15f);
    glVertex2f(-0.62f, 0.0f);
    glVertex2f(-0.75f, 0.0f);

    glEnd();

    // Jendela kanan
    glBegin(GL_QUADS);

    glVertex2f(-0.35f, -0.15f);
    glVertex2f(-0.22f, -0.15f);
    glVertex2f(-0.22f, 0.0f);
    glVertex2f(-0.35f, 0.0f);

    glEnd();

    // Frame jendela
    glColor3f(0.25f, 0.15f, 0.08f);

    glLineWidth(2.0f);

    glBegin(GL_LINES);

    // kiri
    glVertex2f(-0.685f, -0.15f);
    glVertex2f(-0.685f, 0.0f);

    glVertex2f(-0.75f, -0.075f);
    glVertex2f(-0.62f, -0.075f);

    // kanan
    glVertex2f(-0.285f, -0.15f);
    glVertex2f(-0.285f, 0.0f);

    glVertex2f(-0.35f, -0.075f);
    glVertex2f(-0.22f, -0.075f);

    glEnd();
}

// =========================
// POHON
// =========================
void drawTree(float x, float y, float scale) {

    // Batang
    glColor3f(0.35f, 0.2f, 0.08f);

    glBegin(GL_QUADS);

    glVertex2f(x - 0.018f * scale, y - 0.12f * scale);
    glVertex2f(x + 0.018f * scale, y - 0.12f * scale);
    glVertex2f(x + 0.018f * scale, y);
    glVertex2f(x - 0.018f * scale, y);

    glEnd();

    // Daun bawah
    glColor3f(0.0f, 0.4f, 0.08f);
    drawCircle(x, y + 0.05f * scale, 0.08f * scale, 30);

    // Daun tengah
    glColor3f(0.0f, 0.5f, 0.1f);
    drawCircle(x - 0.03f * scale, y + 0.12f * scale, 0.07f * scale, 30);

    drawCircle(x + 0.03f * scale, y + 0.12f * scale, 0.07f * scale, 30);

    // Daun atas
    glColor3f(0.1f, 0.6f, 0.15f);
    drawCircle(x, y + 0.2f * scale, 0.065f * scale, 30);
}

// =========================
// DISPLAY
// =========================
void display() {

    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    updateSkyColor();

    drawStars();
    drawCelestialBodies();
    drawMountains();
    drawCloud(-0.75f,0.43f,1.3f);
    drawCloud(-0.15f,0.55f,1.0f);
    drawCloud(0.32f,0.45f,1.2f);
    drawGround();
    drawRiver();
    drawPaddyField();
    drawBridge();
    drawRoad();
    drawHouse();

    // =========================
    // POHON
    // =========================

    // Kiri rumah
    drawTree(-0.95f, -0.15f, 1.0f);

    // Depan kiri
    drawTree(-0.9f, -0.55f, 1.3f);

    // Pojok
    drawTree(-0.05f, -0.75f, 1.1f);


    glutSwapBuffers();
}

// =========================
// UPDATE SIANG MALAM
// =========================
void update(int value) {

    float speed = 0.007f;

    // gerakan awan
    cloudOffset += 0.001f;

    // reset kalau sudah keluar layar
    if(cloudOffset > 2.0f){
        cloudOffset = -2.0f;
    }

    if (isDayTime) {

        sunAngle += speed;

        if (sunAngle > 3.1415926f) {

            sunAngle = 0.0f;
            isDayTime = false;
            moonAngle = 0.0f;
        }
    }
    else {

        moonAngle += speed;

        if (moonAngle > 3.1415926f) {

            moonAngle = 0.0f;
            isDayTime = true;
            sunAngle = 0.0f;
        }
    }

    glutPostRedisplay();

    glutTimerFunc(16, update, 0);
}

// =========================
// INIT
// =========================
void init() {

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

    glMatrixMode(GL_PROJECTION);

    glLoadIdentity();

    gluOrtho2D(-1.0, 1.0, -1.0, 1.0);

    glMatrixMode(GL_MODELVIEW);
}

// =========================
// MAIN
// =========================
int main(int argc, char** argv) {

    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);

    glutInitWindowSize(950, 650);

    glutCreateWindow("672023064_Pemandangan Rumah dan Sawah");

    init();

    glutDisplayFunc(display);

    glutTimerFunc(0, update, 0);

    glutMainLoop();

    return 0;
}