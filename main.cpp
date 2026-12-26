#include <windows.h>
#include <GL/glut.h>
#include <math.h>

// ======================= Md Zahidul Islam =======================

int night = 0;
int bhor = 1;
int rain = 0;

GLfloat rainPos = 0.0f;

// 1st nowka
GLfloat position  = -0.6f;
// 2nd nowka
GLfloat position2 =  0.5f;
GLfloat speed  = 0.01f;
GLfloat speed2 = 0.008f;
// 3rd nowka
GLfloat position3 = 0.2f;
// 4th nowka
GLfloat position4 = -0.2f;
GLfloat speed3 = 0.006f;
GLfloat speed4 = 0.012f;

// megh
GLfloat cloudPos = 0.0f;
// durer dheu
GLfloat srot_dure  = 0.0f;
// majhkhaner dheu
GLfloat srot_majhe = 0.0f;
// kacher dheu
GLfloat srot_kache = 0.0f;
// dheu er jhikmik
GLfloat dheu_kapa  = 0.0f;
// bristite gacher dol
GLfloat gacher_dol = 0.0f;
// gacher dol er speed
GLfloat gacher_dol_speed = -0.0015f;
// nagor dola
GLfloat wheelAngle = 0.0f;
// biddut er ghurnon
GLfloat fanAngle = 0.0f;

// surjer kon
GLfloat surjer_kon  = 180.0f;
// chander konnnn
GLfloat chander_kon = 180.0f;
// surjo
GLfloat sunX  = -0.85f;
// surjo
GLfloat sunY  = 0.1f;
// chand
GLfloat moonX = -0.85f;
// chand
GLfloat moonY = 0.1f;
// 1 = pakhi, 2 = nodi, 3 = rat, 4 = bristi
int bajche = 0;
// bhor (second)
int bhor_sec = 12;
// din (second)
int din_sec  = 15;
// rat (second)
int rat_sec  = 12;
// scene er shomoy
int scene_somoy = 0;

// surjer alo (0 - 1)
GLfloat surjer_alo = 0.0f;
// shondhya (0 - 1)
GLfloat shondhya = 0.0f;
// chander alo (0 - 1)
GLfloat rater_alo = 0.0f;
// bijli r shomoy
int bijli_somoy = 0;
// 1 = bijli
int bijli = 0;
// bijli r jayga
GLfloat bijli_x = 0.12f;

// 1 = timer deya hoyeche
int timer_deya = 0;
// 50 = normal speed, 25 = double speed
int update_somoy = 50;

// pakhi
GLfloat pakhir_position = 0.0f;


void sound();

void update(int value) {
    // 1st nowka
    if (position > 1.3f)
        position = -1.3f;
    position += speed;

    // 2nd nowka
    if (position2 < -1.3f)
        position2 = 1.3f;
    position2 -= speed2;

    // 3rd nowka
    if (position3 > 1.3f)
        position3 = -1.3f;
    position3 += speed3;

    // 4th nowka
    if (position4 < -1.3f)
        position4 = 1.3f;
    position4 -= speed4;

    // megh
    if (cloudPos > 2.0f)
        cloudPos = 0.0f;
    cloudPos += 0.002f;

    // nodir srot
    srot_dure += 0.002f;
    if (srot_dure > 2.0f)  srot_dure = 0.0f;
    srot_majhe += 0.0035f;
    if (srot_majhe > 2.0f) srot_majhe = 0.0f;
    srot_kache += 0.005f;
    if (srot_kache > 2.0f) srot_kache = 0.0f;
    dheu_kapa += 0.15f;

    // nagor dola
    if (night == 0 && bhor == 0)
        wheelAngle += 1.0f;

    // biddut er ghurnon
    if (rain == 1)
        fanAngle += 18.0f;
    else
        fanAngle += 6.0f;

    // bristite gacher dol
    if (rain == 1) {
        gacher_dol += gacher_dol_speed;
        if (gacher_dol < -0.012f)
            gacher_dol_speed = 0.0015f;
        if (gacher_dol > 0.0f)
            gacher_dol_speed = -0.0015f;
    }
    else
        gacher_dol = 0.0f;

    // pakhi
    if (pakhir_position > 2.0f)
        pakhir_position = 0.0f;
    pakhir_position += 0.006f;

    // bristi
    if (rain == 1) {
        rainPos -= 0.03f;
        if (rainPos < -0.15f)
            rainPos = 0.0f;
    }

    scene_somoy++;

    // bijli
    if (rain == 1) {
        bijli_somoy++;
        if (bijli_somoy % 60 == 0)
        {
            if (bijli_x < 0.0f) bijli_x = 0.12f;
            else                bijli_x = -0.85f;
        }
        if (bijli_somoy % 60 < 3)
            bijli = 1;
        else
            bijli = 0;
    }
    else
        bijli = 0;

    // rat e chand
    if (night == 1) {
        if (chander_kon > 0.0f)
            chander_kon -= 180.0f / (rat_sec * 20);
        moonX = 0.85f * cos(chander_kon * 3.1416f / 180.0f);
        moonY = 0.1f + 0.72f * sin(chander_kon * 3.1416f / 180.0f);

        float namar_shomoy = rat_sec * 20 * 0.37f;
        float uthar_shomoy = rat_sec * 20 * 0.35f;
        if (scene_somoy <= uthar_shomoy) {
            rater_alo += 1.0f / uthar_shomoy;
            if (rater_alo > 1.0f)
                rater_alo = 1.0f;
        }
        if (scene_somoy > rat_sec * 20 * 0.6f) {
            rater_alo -= 1.0f / namar_shomoy;
            if (rater_alo < 0.0f)
                rater_alo = 0.0f;
        }
    }




    // ======================= Mahir Mohtab Ayman =======================
    // bhor e surjer alo
    if (bhor == 1 && surjer_alo < 1.0f)
        surjer_alo += 1.0f / ((bhor_sec - 1) * 20);

    // bhor e surjo uthbe
    if (bhor == 1 && surjer_kon > 150.0f)
        surjer_kon -= 30.0f / ((bhor_sec - 1) * 20);

    // din e surjo purbo theke poschim e jabe
    if (night == 0 && bhor == 0 && surjer_kon > 0.0f)
        surjer_kon -= 150.0f / (din_sec * 20);

    // surjer jayga
    sunX = 0.85f * cos(surjer_kon * 3.1416f / 180.0f);
    sunY = 0.1f + 0.72f * sin(surjer_kon * 3.1416f / 180.0f);

    // shondhya
    if (night == 0 && bhor == 0 && scene_somoy > din_sec * 20 * 0.6f) {
        float namar_shomoy = din_sec * 20 * 0.38f;
        surjer_alo -= 1.0f / namar_shomoy;
        if (surjer_alo < 0.0f)
            surjer_alo = 0.0f;
        shondhya += 1.0f / namar_shomoy;
        if (shondhya > 1.0f)
            shondhya = 1.0f;
    }


    sound();

    glutPostRedisplay();
    glutTimerFunc(update_somoy, update, 0);
}


// puro gram
void drawGram() {
    // ---------------- Akash ----------------
    float akash_r, akash_g, akash_b;
    if (night == 1) {
        // rat
        akash_r = 30 + (6 - 30) * rater_alo;
        akash_g = 25 + (13 - 25) * rater_alo;
        akash_b = 60 + (42 - 60) * rater_alo;
    }
    else if (bhor == 1) {
        // bhor
        if (surjer_alo < 0.5f) {
            float t = surjer_alo / 0.5f;
            akash_r = 30 + (250 - 30) * t;
            akash_g = 25 + (190 - 25) * t;
            akash_b = 60 + (150 - 60) * t;
        }
        else {
            float t = (surjer_alo - 0.5f) / 0.5f;
            akash_r = 250 + (135 - 250) * t;
            akash_g = 190 + (206 - 190) * t;
            akash_b = 150 + (235 - 150) * t;
        }
    }
    else if (shondhya < 0.6f) {
        // din
        float t = shondhya / 0.6f;
        akash_r = 135 + (250 - 135) * t;
        akash_g = 206 + (140 - 206) * t;
        akash_b = 235 + (100 - 235) * t;
    }
    else {
        // shondhya
        float t = (shondhya - 0.6f) / 0.4f;
        akash_r = 250 + (30 - 250) * t;
        akash_g = 140 + (25 - 140) * t;
        akash_b = 100 + (60 - 100) * t;
    }
    if (rain == 1 && night == 0) {
        akash_r = 150; akash_g = 160; akash_b = 170;
    }
    if (bijli == 1) {
        akash_r = 180; akash_g = 187; akash_b = 205;
    }
    glClearColor(akash_r / 255.0f, akash_g / 255.0f, akash_b / 255.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    // janala r bati
    float bati = 0.3f + 0.7f * rater_alo;

    if (night == 0) {
        // Surjo
        glEnable(GL_LIGHTING);

        // surjer charpashe alo
        if (rain == 0) {
            float step = 0.07f - 0.045f * surjer_alo;
            for (int k = 4; k >= 1; k--) {
                float t = (5 - k) / 5.0f;
                GLfloat surjer_charpash[] = {5.0f * (akash_r + (255 - akash_r) * t) / 255.0f,
                                             5.0f * (akash_g + (175 - akash_g) * t) / 255.0f,
                                             5.0f * (akash_b + (70 - akash_b) * t) / 255.0f, 1.0f};
                glLightModelfv(GL_LIGHT_MODEL_AMBIENT, surjer_charpash);
                glBegin(GL_POLYGON);
                for (int angle = 0; angle <= 360; angle++)
                {
                    float rad = angle * 3.1416 / 180;
                    float x = (0.12f + k * step) * cos(rad) * 0.625;
                    float y = (0.12f + k * step) * sin(rad);
                    glVertex2f(sunX + x, sunY + y);
                }
                glEnd();
            }
        }

        GLfloat surjer_ambient[] = {5.0f * (0.7f + 0.3f * surjer_alo),
                                    5.0f * (0.35f + 0.47f * surjer_alo),
                                    5.0f * (0.1f + 0.13f * surjer_alo), 1.0f};
        glLightModelfv(GL_LIGHT_MODEL_AMBIENT, surjer_ambient);
        if (rain == 0) {
            glBegin(GL_POLYGON);
            for (int angle = 0; angle <= 360; angle++)
            {
                float rad = angle * 3.1416 / 180;
                float x = 0.12f * cos(rad) * 0.625;
                float y = 0.12f * sin(rad);
                glVertex2f(sunX + x, sunY + y);
            }
            glEnd();
        }
        glDisable(GL_LIGHTING);




        // ======================= Pallobi Roy =======================
        // Shada megh
        if (rain == 0) {
            glColor3f(1.0f, 1.0f, 1.0f);
            glPushMatrix();
            glTranslatef(cloudPos, 0.0f, 0.0f);

            // 1st megh (5 ta circle)
            glBegin(GL_POLYGON);
            for (int angle = 0; angle <= 360; angle++)
            {
                float rad = angle * 3.1416 / 180;
                float x = 0.06f * cos(rad) * 0.625;
                float y = 0.06f * sin(rad);
                glVertex2f(-0.85f + x, 0.6f + y);
            }
            glEnd();
            glBegin(GL_POLYGON);
            for (int angle = 0; angle <= 360; angle++)
            {
                float rad = angle * 3.1416 / 180;
                float x = 0.085f * cos(rad) * 0.625;
                float y = 0.085f * sin(rad);
                glVertex2f(-0.8f + x, 0.64f + y);
            }
            glEnd();
            glBegin(GL_POLYGON);
            for (int angle = 0; angle <= 360; angle++)
            {
                float rad = angle * 3.1416 / 180;
                float x = 0.075f * cos(rad) * 0.625;
                float y = 0.075f * sin(rad);
                glVertex2f(-0.74f + x, 0.65f + y);
            }
            glEnd();
            glBegin(GL_POLYGON);
            for (int angle = 0; angle <= 360; angle++)
            {
                float rad = angle * 3.1416 / 180;
                float x = 0.06f * cos(rad) * 0.625;
                float y = 0.06f * sin(rad);
                glVertex2f(-0.69f + x, 0.6f + y);
            }
            glEnd();
            glBegin(GL_POLYGON);
            for (int angle = 0; angle <= 360; angle++)
            {
                float rad = angle * 3.1416 / 180;
                float x = 0.065f * cos(rad) * 0.625;
                float y = 0.065f * sin(rad);
                glVertex2f(-0.77f + x, 0.59f + y);
            }
            glEnd();

            // 2nd megh (5 ta circle)
            glBegin(GL_POLYGON);
            for (int angle = 0; angle <= 360; angle++)
            {
                float rad = angle * 3.1416 / 180;
                float x = 0.06f * cos(rad) * 0.625;
                float y = 0.06f * sin(rad);
                glVertex2f(-0.35f + x, 0.82f + y);
            }
            glEnd();
            glBegin(GL_POLYGON);
            for (int angle = 0; angle <= 360; angle++)
            {
                float rad = angle * 3.1416 / 180;
                float x = 0.085f * cos(rad) * 0.625;
                float y = 0.085f * sin(rad);
                glVertex2f(-0.3f + x, 0.86f + y);
            }
            glEnd();
            glBegin(GL_POLYGON);
            for (int angle = 0; angle <= 360; angle++)
            {
                float rad = angle * 3.1416 / 180;
                float x = 0.075f * cos(rad) * 0.625;
                float y = 0.075f * sin(rad);
                glVertex2f(-0.24f + x, 0.87f + y);
            }
            glEnd();
            glBegin(GL_POLYGON);
            for (int angle = 0; angle <= 360; angle++)
            {
                float rad = angle * 3.1416 / 180;
                float x = 0.06f * cos(rad) * 0.625;
                float y = 0.06f * sin(rad);
                glVertex2f(-0.19f + x, 0.82f + y);
            }
            glEnd();
            glBegin(GL_POLYGON);
            for (int angle = 0; angle <= 360; angle++)
            {
                float rad = angle * 3.1416 / 180;
                float x = 0.065f * cos(rad) * 0.625;
                float y = 0.065f * sin(rad);
                glVertex2f(-0.27f + x, 0.81f + y);
            }
            glEnd();

            // 3rd megh (5 ta circle)
            glBegin(GL_POLYGON);
            for (int angle = 0; angle <= 360; angle++)
            {
                float rad = angle * 3.1416 / 180;
                float x = 0.06f * cos(rad) * 0.625;
                float y = 0.06f * sin(rad);
                glVertex2f(0.15f + x, 0.62f + y);
            }
            glEnd();
            glBegin(GL_POLYGON);
            for (int angle = 0; angle <= 360; angle++)
            {
                float rad = angle * 3.1416 / 180;
                float x = 0.085f * cos(rad) * 0.625;
                float y = 0.085f * sin(rad);
                glVertex2f(0.2f + x, 0.66f + y);
            }
            glEnd();
            glBegin(GL_POLYGON);
            for (int angle = 0; angle <= 360; angle++)
            {
                float rad = angle * 3.1416 / 180;
                float x = 0.075f * cos(rad) * 0.625;
                float y = 0.075f * sin(rad);
                glVertex2f(0.26f + x, 0.67f + y);
            }
            glEnd();
            glBegin(GL_POLYGON);
            for (int angle = 0; angle <= 360; angle++)
            {
                float rad = angle * 3.1416 / 180;
                float x = 0.06f * cos(rad) * 0.625;
                float y = 0.06f * sin(rad);
                glVertex2f(0.31f + x, 0.62f + y);
            }
            glEnd();
            glBegin(GL_POLYGON);
            for (int angle = 0; angle <= 360; angle++)
            {
                float rad = angle * 3.1416 / 180;
                float x = 0.065f * cos(rad) * 0.625;
                float y = 0.065f * sin(rad);
                glVertex2f(0.23f + x, 0.61f + y);
            }
            glEnd();

            // 4th megh (5 ta circle)
            glBegin(GL_POLYGON);
            for (int angle = 0; angle <= 360; angle++)
            {
                float rad = angle * 3.1416 / 180;
                float x = 0.06f * cos(rad) * 0.625;
                float y = 0.06f * sin(rad);
                glVertex2f(0.55f + x, 0.86f + y);
            }
            glEnd();
            glBegin(GL_POLYGON);
            for (int angle = 0; angle <= 360; angle++)
            {
                float rad = angle * 3.1416 / 180;
                float x = 0.085f * cos(rad) * 0.625;
                float y = 0.085f * sin(rad);
                glVertex2f(0.6f + x, 0.9f + y);
            }
            glEnd();
            glBegin(GL_POLYGON);
            for (int angle = 0; angle <= 360; angle++)
            {
                float rad = angle * 3.1416 / 180;
                float x = 0.075f * cos(rad) * 0.625;
                float y = 0.075f * sin(rad);
                glVertex2f(0.66f + x, 0.91f + y);
            }
            glEnd();
            glBegin(GL_POLYGON);
            for (int angle = 0; angle <= 360; angle++)
            {
                float rad = angle * 3.1416 / 180;
                float x = 0.06f * cos(rad) * 0.625;
                float y = 0.06f * sin(rad);
                glVertex2f(0.71f + x, 0.86f + y);
            }
            glEnd();
            glBegin(GL_POLYGON);
            for (int angle = 0; angle <= 360; angle++)
            {
                float rad = angle * 3.1416 / 180;
                float x = 0.065f * cos(rad) * 0.625;
                float y = 0.065f * sin(rad);
                glVertex2f(0.63f + x, 0.85f + y);
            }
            glEnd();
            glPopMatrix();

            // 2nd dol
            glPushMatrix();
            glTranslatef(cloudPos - 2.0f, 0.0f, 0.0f);

            // 1st megh (2nd dol) (5 ta circle)
            glBegin(GL_POLYGON);
            for (int angle = 0; angle <= 360; angle++)
            {
                float rad = angle * 3.1416 / 180;
                float x = 0.06f * cos(rad) * 0.625;
                float y = 0.06f * sin(rad);
                glVertex2f(-0.85f + x, 0.6f + y);
            }
            glEnd();
            glBegin(GL_POLYGON);
            for (int angle = 0; angle <= 360; angle++)
            {
                float rad = angle * 3.1416 / 180;
                float x = 0.085f * cos(rad) * 0.625;
                float y = 0.085f * sin(rad);
                glVertex2f(-0.8f + x, 0.64f + y);
            }
            glEnd();
            glBegin(GL_POLYGON);
            for (int angle = 0; angle <= 360; angle++)
            {
                float rad = angle * 3.1416 / 180;
                float x = 0.075f * cos(rad) * 0.625;
                float y = 0.075f * sin(rad);
                glVertex2f(-0.74f + x, 0.65f + y);
            }
            glEnd();
            glBegin(GL_POLYGON);
            for (int angle = 0; angle <= 360; angle++)
            {
                float rad = angle * 3.1416 / 180;
                float x = 0.06f * cos(rad) * 0.625;
                float y = 0.06f * sin(rad);
                glVertex2f(-0.69f + x, 0.6f + y);
            }
            glEnd();
            glBegin(GL_POLYGON);
            for (int angle = 0; angle <= 360; angle++)
            {
                float rad = angle * 3.1416 / 180;
                float x = 0.065f * cos(rad) * 0.625;
                float y = 0.065f * sin(rad);
                glVertex2f(-0.77f + x, 0.59f + y);
            }
            glEnd();

            // 2nd megh (2nd dol) (5 ta circle)
            glBegin(GL_POLYGON);
            for (int angle = 0; angle <= 360; angle++)
            {
                float rad = angle * 3.1416 / 180;
                float x = 0.06f * cos(rad) * 0.625;
                float y = 0.06f * sin(rad);
                glVertex2f(-0.35f + x, 0.82f + y);
            }
            glEnd();
            glBegin(GL_POLYGON);
            for (int angle = 0; angle <= 360; angle++)
            {
                float rad = angle * 3.1416 / 180;
                float x = 0.085f * cos(rad) * 0.625;
                float y = 0.085f * sin(rad);
                glVertex2f(-0.3f + x, 0.86f + y);
            }
            glEnd();
            glBegin(GL_POLYGON);
            for (int angle = 0; angle <= 360; angle++)
            {
                float rad = angle * 3.1416 / 180;
                float x = 0.075f * cos(rad) * 0.625;
                float y = 0.075f * sin(rad);
                glVertex2f(-0.24f + x, 0.87f + y);
            }
            glEnd();
            glBegin(GL_POLYGON);
            for (int angle = 0; angle <= 360; angle++)
            {
                float rad = angle * 3.1416 / 180;
                float x = 0.06f * cos(rad) * 0.625;
                float y = 0.06f * sin(rad);
                glVertex2f(-0.19f + x, 0.82f + y);
            }
            glEnd();
            glBegin(GL_POLYGON);
            for (int angle = 0; angle <= 360; angle++)
            {
                float rad = angle * 3.1416 / 180;
                float x = 0.065f * cos(rad) * 0.625;
                float y = 0.065f * sin(rad);
                glVertex2f(-0.27f + x, 0.81f + y);
            }
            glEnd();

            // 3rd megh (2nd dol) (5 ta circle)
            glBegin(GL_POLYGON);
            for (int angle = 0; angle <= 360; angle++)
            {
                float rad = angle * 3.1416 / 180;
                float x = 0.06f * cos(rad) * 0.625;
                float y = 0.06f * sin(rad);
                glVertex2f(0.15f + x, 0.62f + y);
            }
            glEnd();
            glBegin(GL_POLYGON);
            for (int angle = 0; angle <= 360; angle++)
            {
                float rad = angle * 3.1416 / 180;
                float x = 0.085f * cos(rad) * 0.625;
                float y = 0.085f * sin(rad);
                glVertex2f(0.2f + x, 0.66f + y);
            }
            glEnd();
            glBegin(GL_POLYGON);
            for (int angle = 0; angle <= 360; angle++)
            {
                float rad = angle * 3.1416 / 180;
                float x = 0.075f * cos(rad) * 0.625;
                float y = 0.075f * sin(rad);
                glVertex2f(0.26f + x, 0.67f + y);
            }
            glEnd();
            glBegin(GL_POLYGON);
            for (int angle = 0; angle <= 360; angle++)
            {
                float rad = angle * 3.1416 / 180;
                float x = 0.06f * cos(rad) * 0.625;
                float y = 0.06f * sin(rad);
                glVertex2f(0.31f + x, 0.62f + y);
            }
            glEnd();
            glBegin(GL_POLYGON);
            for (int angle = 0; angle <= 360; angle++)
            {
                float rad = angle * 3.1416 / 180;
                float x = 0.065f * cos(rad) * 0.625;
                float y = 0.065f * sin(rad);
                glVertex2f(0.23f + x, 0.61f + y);
            }
            glEnd();

            // 4th megh (2nd dol) (5 ta circle)
            glBegin(GL_POLYGON);
            for (int angle = 0; angle <= 360; angle++)
            {
                float rad = angle * 3.1416 / 180;
                float x = 0.06f * cos(rad) * 0.625;
                float y = 0.06f * sin(rad);
                glVertex2f(0.55f + x, 0.86f + y);
            }
            glEnd();
            glBegin(GL_POLYGON);
            for (int angle = 0; angle <= 360; angle++)
            {
                float rad = angle * 3.1416 / 180;
                float x = 0.085f * cos(rad) * 0.625;
                float y = 0.085f * sin(rad);
                glVertex2f(0.6f + x, 0.9f + y);
            }
            glEnd();
            glBegin(GL_POLYGON);
            for (int angle = 0; angle <= 360; angle++)
            {
                float rad = angle * 3.1416 / 180;
                float x = 0.075f * cos(rad) * 0.625;
                float y = 0.075f * sin(rad);
                glVertex2f(0.66f + x, 0.91f + y);
            }
            glEnd();
            glBegin(GL_POLYGON);
            for (int angle = 0; angle <= 360; angle++)
            {
                float rad = angle * 3.1416 / 180;
                float x = 0.06f * cos(rad) * 0.625;
                float y = 0.06f * sin(rad);
                glVertex2f(0.71f + x, 0.86f + y);
            }
            glEnd();
            glBegin(GL_POLYGON);
            for (int angle = 0; angle <= 360; angle++)
            {
                float rad = angle * 3.1416 / 180;
                float x = 0.065f * cos(rad) * 0.625;
                float y = 0.065f * sin(rad);
                glVertex2f(0.63f + x, 0.85f + y);
            }
            glEnd();
            glPopMatrix();
        }
    }




    // ======================= Md Zahidul Islam =======================
    else {
        // Tara
        if (rain == 0) {
            // ujjal tara
            glColor3f(0.95f, 0.96f, 1.0f);
            glBegin(GL_QUADS);
                glVertex2f(0.899f, 0.972f);  glVertex2f(0.904f, 0.972f);  glVertex2f(0.904f, 0.98f);  glVertex2f(0.899f, 0.98f);
                glVertex2f(-0.46f, 0.964f);  glVertex2f(-0.455f, 0.964f);  glVertex2f(-0.455f, 0.972f);  glVertex2f(-0.46f, 0.972f);
                glVertex2f(0.811f, 0.963f);  glVertex2f(0.816f, 0.963f);  glVertex2f(0.816f, 0.971f);  glVertex2f(0.811f, 0.971f);
                glVertex2f(-0.214f, 0.823f);  glVertex2f(-0.209f, 0.823f);  glVertex2f(-0.209f, 0.831f);  glVertex2f(-0.214f, 0.831f);
                glVertex2f(-0.646f, 0.782f);  glVertex2f(-0.641f, 0.782f);  glVertex2f(-0.641f, 0.79f);  glVertex2f(-0.646f, 0.79f);
                glVertex2f(-0.449f, 0.692f);  glVertex2f(-0.444f, 0.692f);  glVertex2f(-0.444f, 0.7f);  glVertex2f(-0.449f, 0.7f);
                glVertex2f(0.646f, 0.673f);  glVertex2f(0.651f, 0.673f);  glVertex2f(0.651f, 0.681f);  glVertex2f(0.646f, 0.681f);
                glVertex2f(0.355f, 0.6f);  glVertex2f(0.36f, 0.6f);  glVertex2f(0.36f, 0.608f);  glVertex2f(0.355f, 0.608f);
                glVertex2f(-0.361f, 0.582f);  glVertex2f(-0.356f, 0.582f);  glVertex2f(-0.356f, 0.59f);  glVertex2f(-0.361f, 0.59f);
                glVertex2f(0.266f, 0.581f);  glVertex2f(0.271f, 0.581f);  glVertex2f(0.271f, 0.589f);  glVertex2f(0.266f, 0.589f);
                glVertex2f(0.353f, 0.528f);  glVertex2f(0.358f, 0.528f);  glVertex2f(0.358f, 0.536f);  glVertex2f(0.353f, 0.536f);
                glVertex2f(0.522f, 0.493f);  glVertex2f(0.527f, 0.493f);  glVertex2f(0.527f, 0.501f);  glVertex2f(0.522f, 0.501f);
                glVertex2f(0.863f, 0.471f);  glVertex2f(0.868f, 0.471f);  glVertex2f(0.868f, 0.479f);  glVertex2f(0.863f, 0.479f);
                glVertex2f(0.095f, 0.47f);  glVertex2f(0.1f, 0.47f);  glVertex2f(0.1f, 0.478f);  glVertex2f(0.095f, 0.478f);
                glVertex2f(0.06f, 0.441f);  glVertex2f(0.065f, 0.441f);  glVertex2f(0.065f, 0.449f);  glVertex2f(0.06f, 0.449f);
                glVertex2f(0.848f, 0.396f);  glVertex2f(0.853f, 0.396f);  glVertex2f(0.853f, 0.404f);  glVertex2f(0.848f, 0.404f);
                glVertex2f(0.294f, 0.308f);  glVertex2f(0.299f, 0.308f);  glVertex2f(0.299f, 0.316f);  glVertex2f(0.294f, 0.316f);
                glVertex2f(-0.64f, 0.257f);  glVertex2f(-0.635f, 0.257f);  glVertex2f(-0.635f, 0.265f);  glVertex2f(-0.64f, 0.265f);
                glVertex2f(0.197f, 0.216f);  glVertex2f(0.202f, 0.216f);  glVertex2f(0.202f, 0.224f);  glVertex2f(0.197f, 0.224f);
                glVertex2f(-0.606f, 0.144f);  glVertex2f(-0.601f, 0.144f);  glVertex2f(-0.601f, 0.152f);  glVertex2f(-0.606f, 0.152f);
                glVertex2f(0.226f, 0.122f);  glVertex2f(0.231f, 0.122f);  glVertex2f(0.231f, 0.13f);  glVertex2f(0.226f, 0.13f);
                glVertex2f(-0.765f, 0.078f);  glVertex2f(-0.76f, 0.078f);  glVertex2f(-0.76f, 0.086f);  glVertex2f(-0.765f, 0.086f);
                glVertex2f(-0.906f, 0.071f);  glVertex2f(-0.901f, 0.071f);  glVertex2f(-0.901f, 0.079f);  glVertex2f(-0.906f, 0.079f);
                glVertex2f(0.68f, 0.06f);  glVertex2f(0.685f, 0.06f);  glVertex2f(0.685f, 0.068f);  glVertex2f(0.68f, 0.068f);
            glEnd();

            // majhari tara
            glColor3f(0.7f, 0.78f, 0.9f);
            glBegin(GL_QUADS);
                glVertex2f(-0.869f, 0.977f);  glVertex2f(-0.8665f, 0.977f);  glVertex2f(-0.8665f, 0.981f);  glVertex2f(-0.869f, 0.981f);
                glVertex2f(-0.027f, 0.956f);  glVertex2f(-0.0245f, 0.956f);  glVertex2f(-0.0245f, 0.96f);  glVertex2f(-0.027f, 0.96f);
                glVertex2f(0.987f, 0.949f);  glVertex2f(0.9895f, 0.949f);  glVertex2f(0.9895f, 0.953f);  glVertex2f(0.987f, 0.953f);
                glVertex2f(-0.575f, 0.94f);  glVertex2f(-0.5725f, 0.94f);  glVertex2f(-0.5725f, 0.944f);  glVertex2f(-0.575f, 0.944f);
                glVertex2f(-0.233f, 0.928f);  glVertex2f(-0.2305f, 0.928f);  glVertex2f(-0.2305f, 0.932f);  glVertex2f(-0.233f, 0.932f);
                glVertex2f(0.838f, 0.922f);  glVertex2f(0.8405f, 0.922f);  glVertex2f(0.8405f, 0.926f);  glVertex2f(0.838f, 0.926f);
                glVertex2f(-0.435f, 0.917f);  glVertex2f(-0.4325f, 0.917f);  glVertex2f(-0.4325f, 0.921f);  glVertex2f(-0.435f, 0.921f);
                glVertex2f(-0.982f, 0.913f);  glVertex2f(-0.9795f, 0.913f);  glVertex2f(-0.9795f, 0.917f);  glVertex2f(-0.982f, 0.917f);
                glVertex2f(0.106f, 0.895f);  glVertex2f(0.1085f, 0.895f);  glVertex2f(0.1085f, 0.899f);  glVertex2f(0.106f, 0.899f);
                glVertex2f(0.871f, 0.88f);  glVertex2f(0.8735f, 0.88f);  glVertex2f(0.8735f, 0.884f);  glVertex2f(0.871f, 0.884f);
                glVertex2f(-0.051f, 0.871f);  glVertex2f(-0.0485f, 0.871f);  glVertex2f(-0.0485f, 0.875f);  glVertex2f(-0.051f, 0.875f);
                glVertex2f(0.733f, 0.867f);  glVertex2f(0.7355f, 0.867f);  glVertex2f(0.7355f, 0.871f);  glVertex2f(0.733f, 0.871f);
                glVertex2f(0.362f, 0.86f);  glVertex2f(0.3645f, 0.86f);  glVertex2f(0.3645f, 0.864f);  glVertex2f(0.362f, 0.864f);
                glVertex2f(0.2f, 0.832f);  glVertex2f(0.2025f, 0.832f);  glVertex2f(0.2025f, 0.836f);  glVertex2f(0.2f, 0.836f);
                glVertex2f(0.237f, 0.827f);  glVertex2f(0.2395f, 0.827f);  glVertex2f(0.2395f, 0.831f);  glVertex2f(0.237f, 0.831f);
                glVertex2f(0.41f, 0.807f);  glVertex2f(0.4125f, 0.807f);  glVertex2f(0.4125f, 0.811f);  glVertex2f(0.41f, 0.811f);
                glVertex2f(-0.76f, 0.806f);  glVertex2f(-0.7575f, 0.806f);  glVertex2f(-0.7575f, 0.81f);  glVertex2f(-0.76f, 0.81f);
                glVertex2f(0.066f, 0.801f);  glVertex2f(0.0685f, 0.801f);  glVertex2f(0.0685f, 0.805f);  glVertex2f(0.066f, 0.805f);
                glVertex2f(-0.906f, 0.796f);  glVertex2f(-0.9035f, 0.796f);  glVertex2f(-0.9035f, 0.8f);  glVertex2f(-0.906f, 0.8f);
                glVertex2f(0.975f, 0.785f);  glVertex2f(0.9775f, 0.785f);  glVertex2f(0.9775f, 0.789f);  glVertex2f(0.975f, 0.789f);
                glVertex2f(-0.408f, 0.778f);  glVertex2f(-0.4055f, 0.778f);  glVertex2f(-0.4055f, 0.782f);  glVertex2f(-0.408f, 0.782f);
                glVertex2f(0.191f, 0.775f);  glVertex2f(0.1935f, 0.775f);  glVertex2f(0.1935f, 0.779f);  glVertex2f(0.191f, 0.779f);
                glVertex2f(-0.683f, 0.761f);  glVertex2f(-0.6805f, 0.761f);  glVertex2f(-0.6805f, 0.765f);  glVertex2f(-0.683f, 0.765f);
                glVertex2f(-0.076f, 0.753f);  glVertex2f(-0.0735f, 0.753f);  glVertex2f(-0.0735f, 0.757f);  glVertex2f(-0.076f, 0.757f);
                glVertex2f(0.893f, 0.715f);  glVertex2f(0.8955f, 0.715f);  glVertex2f(0.8955f, 0.719f);  glVertex2f(0.893f, 0.719f);
                glVertex2f(0.075f, 0.71f);  glVertex2f(0.0775f, 0.71f);  glVertex2f(0.0775f, 0.714f);  glVertex2f(0.075f, 0.714f);
                glVertex2f(-0.968f, 0.694f);  glVertex2f(-0.9655f, 0.694f);  glVertex2f(-0.9655f, 0.698f);  glVertex2f(-0.968f, 0.698f);
                glVertex2f(0.784f, 0.693f);  glVertex2f(0.7865f, 0.693f);  glVertex2f(0.7865f, 0.697f);  glVertex2f(0.784f, 0.697f);
                glVertex2f(-0.881f, 0.684f);  glVertex2f(-0.8785f, 0.684f);  glVertex2f(-0.8785f, 0.688f);  glVertex2f(-0.881f, 0.688f);
                glVertex2f(-0.01f, 0.684f);  glVertex2f(-0.0075f, 0.684f);  glVertex2f(-0.0075f, 0.688f);  glVertex2f(-0.01f, 0.688f);
                glVertex2f(-0.067f, 0.66f);  glVertex2f(-0.0645f, 0.66f);  glVertex2f(-0.0645f, 0.664f);  glVertex2f(-0.067f, 0.664f);
                glVertex2f(0.21f, 0.656f);  glVertex2f(0.2125f, 0.656f);  glVertex2f(0.2125f, 0.66f);  glVertex2f(0.21f, 0.66f);
                glVertex2f(-0.399f, 0.648f);  glVertex2f(-0.3965f, 0.648f);  glVertex2f(-0.3965f, 0.652f);  glVertex2f(-0.399f, 0.652f);
                glVertex2f(-0.839f, 0.629f);  glVertex2f(-0.8365f, 0.629f);  glVertex2f(-0.8365f, 0.633f);  glVertex2f(-0.839f, 0.633f);
                glVertex2f(0.161f, 0.625f);  glVertex2f(0.1635f, 0.625f);  glVertex2f(0.1635f, 0.629f);  glVertex2f(0.161f, 0.629f);
                glVertex2f(0.656f, 0.625f);  glVertex2f(0.6585f, 0.625f);  glVertex2f(0.6585f, 0.629f);  glVertex2f(0.656f, 0.629f);
                glVertex2f(-0.122f, 0.619f);  glVertex2f(-0.1195f, 0.619f);  glVertex2f(-0.1195f, 0.623f);  glVertex2f(-0.122f, 0.623f);
                glVertex2f(-0.493f, 0.617f);  glVertex2f(-0.4905f, 0.617f);  glVertex2f(-0.4905f, 0.621f);  glVertex2f(-0.493f, 0.621f);
                glVertex2f(-0.307f, 0.616f);  glVertex2f(-0.3045f, 0.616f);  glVertex2f(-0.3045f, 0.62f);  glVertex2f(-0.307f, 0.62f);
                glVertex2f(0.918f, 0.593f);  glVertex2f(0.9205f, 0.593f);  glVertex2f(0.9205f, 0.597f);  glVertex2f(0.918f, 0.597f);
                glVertex2f(0.812f, 0.591f);  glVertex2f(0.8145f, 0.591f);  glVertex2f(0.8145f, 0.595f);  glVertex2f(0.812f, 0.595f);
                glVertex2f(-0.255f, 0.58f);  glVertex2f(-0.2525f, 0.58f);  glVertex2f(-0.2525f, 0.584f);  glVertex2f(-0.255f, 0.584f);
                glVertex2f(0.105f, 0.574f);  glVertex2f(0.1075f, 0.574f);  glVertex2f(0.1075f, 0.578f);  glVertex2f(0.105f, 0.578f);
                glVertex2f(0.546f, 0.564f);  glVertex2f(0.5485f, 0.564f);  glVertex2f(0.5485f, 0.568f);  glVertex2f(0.546f, 0.568f);
                glVertex2f(-0.979f, 0.558f);  glVertex2f(-0.9765f, 0.558f);  glVertex2f(-0.9765f, 0.562f);  glVertex2f(-0.979f, 0.562f);
                glVertex2f(0.43f, 0.558f);  glVertex2f(0.4325f, 0.558f);  glVertex2f(0.4325f, 0.562f);  glVertex2f(0.43f, 0.562f);
                glVertex2f(-0.731f, 0.534f);  glVertex2f(-0.7285f, 0.534f);  glVertex2f(-0.7285f, 0.538f);  glVertex2f(-0.731f, 0.538f);
                glVertex2f(0.756f, 0.525f);  glVertex2f(0.7585f, 0.525f);  glVertex2f(0.7585f, 0.529f);  glVertex2f(0.756f, 0.529f);
                glVertex2f(-0.212f, 0.523f);  glVertex2f(-0.2095f, 0.523f);  glVertex2f(-0.2095f, 0.527f);  glVertex2f(-0.212f, 0.527f);
                glVertex2f(-0.527f, 0.508f);  glVertex2f(-0.5245f, 0.508f);  glVertex2f(-0.5245f, 0.512f);  glVertex2f(-0.527f, 0.512f);
                glVertex2f(0.449f, 0.503f);  glVertex2f(0.4515f, 0.503f);  glVertex2f(0.4515f, 0.507f);  glVertex2f(0.449f, 0.507f);
                glVertex2f(0.893f, 0.479f);  glVertex2f(0.8955f, 0.479f);  glVertex2f(0.8955f, 0.483f);  glVertex2f(0.893f, 0.483f);
                glVertex2f(-0.089f, 0.465f);  glVertex2f(-0.0865f, 0.465f);  glVertex2f(-0.0865f, 0.469f);  glVertex2f(-0.089f, 0.469f);
                glVertex2f(0.566f, 0.448f);  glVertex2f(0.5685f, 0.448f);  glVertex2f(0.5685f, 0.452f);  glVertex2f(0.566f, 0.452f);
                glVertex2f(0.931f, 0.446f);  glVertex2f(0.9335f, 0.446f);  glVertex2f(0.9335f, 0.45f);  glVertex2f(0.931f, 0.45f);
                glVertex2f(-0.706f, 0.445f);  glVertex2f(-0.7035f, 0.445f);  glVertex2f(-0.7035f, 0.449f);  glVertex2f(-0.706f, 0.449f);
                glVertex2f(-0.587f, 0.442f);  glVertex2f(-0.5845f, 0.442f);  glVertex2f(-0.5845f, 0.446f);  glVertex2f(-0.587f, 0.446f);
                glVertex2f(0.312f, 0.424f);  glVertex2f(0.3145f, 0.424f);  glVertex2f(0.3145f, 0.428f);  glVertex2f(0.312f, 0.428f);
                glVertex2f(0.96f, 0.414f);  glVertex2f(0.9625f, 0.414f);  glVertex2f(0.9625f, 0.418f);  glVertex2f(0.96f, 0.418f);
                glVertex2f(0.402f, 0.396f);  glVertex2f(0.4045f, 0.396f);  glVertex2f(0.4045f, 0.4f);  glVertex2f(0.402f, 0.4f);
                glVertex2f(-0.069f, 0.386f);  glVertex2f(-0.0665f, 0.386f);  glVertex2f(-0.0665f, 0.39f);  glVertex2f(-0.069f, 0.39f);
                glVertex2f(-0.463f, 0.364f);  glVertex2f(-0.4605f, 0.364f);  glVertex2f(-0.4605f, 0.368f);  glVertex2f(-0.463f, 0.368f);
                glVertex2f(-0.328f, 0.363f);  glVertex2f(-0.3255f, 0.363f);  glVertex2f(-0.3255f, 0.367f);  glVertex2f(-0.328f, 0.367f);
                glVertex2f(-0.625f, 0.354f);  glVertex2f(-0.6225f, 0.354f);  glVertex2f(-0.6225f, 0.358f);  glVertex2f(-0.625f, 0.358f);
                glVertex2f(-0.792f, 0.333f);  glVertex2f(-0.7895f, 0.333f);  glVertex2f(-0.7895f, 0.337f);  glVertex2f(-0.792f, 0.337f);
                glVertex2f(0.362f, 0.275f);  glVertex2f(0.3645f, 0.275f);  glVertex2f(0.3645f, 0.279f);  glVertex2f(0.362f, 0.279f);
                glVertex2f(-0.469f, 0.272f);  glVertex2f(-0.4665f, 0.272f);  glVertex2f(-0.4665f, 0.276f);  glVertex2f(-0.469f, 0.276f);
                glVertex2f(-0.504f, 0.26f);  glVertex2f(-0.5015f, 0.26f);  glVertex2f(-0.5015f, 0.264f);  glVertex2f(-0.504f, 0.264f);
                glVertex2f(-0.141f, 0.259f);  glVertex2f(-0.1385f, 0.259f);  glVertex2f(-0.1385f, 0.263f);  glVertex2f(-0.141f, 0.263f);
                glVertex2f(0.321f, 0.257f);  glVertex2f(0.3235f, 0.257f);  glVertex2f(0.3235f, 0.261f);  glVertex2f(0.321f, 0.261f);
                glVertex2f(-0.57f, 0.243f);  glVertex2f(-0.5675f, 0.243f);  glVertex2f(-0.5675f, 0.247f);  glVertex2f(-0.57f, 0.247f);
                glVertex2f(-0.74f, 0.239f);  glVertex2f(-0.7375f, 0.239f);  glVertex2f(-0.7375f, 0.243f);  glVertex2f(-0.74f, 0.243f);
                glVertex2f(-0.032f, 0.227f);  glVertex2f(-0.0295f, 0.227f);  glVertex2f(-0.0295f, 0.231f);  glVertex2f(-0.032f, 0.231f);
                glVertex2f(-0.819f, 0.224f);  glVertex2f(-0.8165f, 0.224f);  glVertex2f(-0.8165f, 0.228f);  glVertex2f(-0.819f, 0.228f);
                glVertex2f(0.061f, 0.222f);  glVertex2f(0.0635f, 0.222f);  glVertex2f(0.0635f, 0.226f);  glVertex2f(0.061f, 0.226f);
                glVertex2f(0.932f, 0.215f);  glVertex2f(0.9345f, 0.215f);  glVertex2f(0.9345f, 0.219f);  glVertex2f(0.932f, 0.219f);
                glVertex2f(0.328f, 0.192f);  glVertex2f(0.3305f, 0.192f);  glVertex2f(0.3305f, 0.196f);  glVertex2f(0.328f, 0.196f);
                glVertex2f(0.514f, 0.191f);  glVertex2f(0.5165f, 0.191f);  glVertex2f(0.5165f, 0.195f);  glVertex2f(0.514f, 0.195f);
                glVertex2f(0.37f, 0.165f);  glVertex2f(0.3725f, 0.165f);  glVertex2f(0.3725f, 0.169f);  glVertex2f(0.37f, 0.169f);
                glVertex2f(-0.147f, 0.158f);  glVertex2f(-0.1445f, 0.158f);  glVertex2f(-0.1445f, 0.162f);  glVertex2f(-0.147f, 0.162f);
                glVertex2f(0.426f, 0.147f);  glVertex2f(0.4285f, 0.147f);  glVertex2f(0.4285f, 0.151f);  glVertex2f(0.426f, 0.151f);
                glVertex2f(-0.753f, 0.146f);  glVertex2f(-0.7505f, 0.146f);  glVertex2f(-0.7505f, 0.15f);  glVertex2f(-0.753f, 0.15f);
                glVertex2f(0.209f, 0.142f);  glVertex2f(0.2115f, 0.142f);  glVertex2f(0.2115f, 0.146f);  glVertex2f(0.209f, 0.146f);
                glVertex2f(-0.91f, 0.127f);  glVertex2f(-0.9075f, 0.127f);  glVertex2f(-0.9075f, 0.131f);  glVertex2f(-0.91f, 0.131f);
                glVertex2f(0.866f, 0.125f);  glVertex2f(0.8685f, 0.125f);  glVertex2f(0.8685f, 0.129f);  glVertex2f(0.866f, 0.129f);
                glVertex2f(0.605f, 0.117f);  glVertex2f(0.6075f, 0.117f);  glVertex2f(0.6075f, 0.121f);  glVertex2f(0.605f, 0.121f);
                glVertex2f(0.032f, 0.115f);  glVertex2f(0.0345f, 0.115f);  glVertex2f(0.0345f, 0.119f);  glVertex2f(0.032f, 0.119f);
                glVertex2f(0.893f, 0.1f);  glVertex2f(0.8955f, 0.1f);  glVertex2f(0.8955f, 0.104f);  glVertex2f(0.893f, 0.104f);
                glVertex2f(0.316f, 0.074f);  glVertex2f(0.3185f, 0.074f);  glVertex2f(0.3185f, 0.078f);  glVertex2f(0.316f, 0.078f);
                glVertex2f(0.517f, 0.06f);  glVertex2f(0.5195f, 0.06f);  glVertex2f(0.5195f, 0.064f);  glVertex2f(0.517f, 0.064f);
                glVertex2f(-0.511f, 0.055f);  glVertex2f(-0.5085f, 0.055f);  glVertex2f(-0.5085f, 0.059f);  glVertex2f(-0.511f, 0.059f);
                glVertex2f(0.771f, 0.048f);  glVertex2f(0.7735f, 0.048f);  glVertex2f(0.7735f, 0.052f);  glVertex2f(0.771f, 0.052f);
                glVertex2f(0.141f, 0.043f);  glVertex2f(0.1435f, 0.043f);  glVertex2f(0.1435f, 0.047f);  glVertex2f(0.141f, 0.047f);
                glVertex2f(-0.618f, 0.039f);  glVertex2f(-0.6155f, 0.039f);  glVertex2f(-0.6155f, 0.043f);  glVertex2f(-0.618f, 0.043f);
                glVertex2f(0.65f, 0.037f);  glVertex2f(0.6525f, 0.037f);  glVertex2f(0.6525f, 0.041f);  glVertex2f(0.65f, 0.041f);
                glVertex2f(-0.706f, 0.031f);  glVertex2f(-0.7035f, 0.031f);  glVertex2f(-0.7035f, 0.035f);  glVertex2f(-0.706f, 0.035f);
                glVertex2f(0.178f, 0.027f);  glVertex2f(0.1805f, 0.027f);  glVertex2f(0.1805f, 0.031f);  glVertex2f(0.178f, 0.031f);
            glEnd();

            // nibhu tara
            glColor3f(0.38f, 0.43f, 0.55f);
            glBegin(GL_QUADS);
                glVertex2f(-0.615f, 0.984f);  glVertex2f(-0.6125f, 0.984f);  glVertex2f(-0.6125f, 0.988f);  glVertex2f(-0.615f, 0.988f);
                glVertex2f(0.401f, 0.969f);  glVertex2f(0.4035f, 0.969f);  glVertex2f(0.4035f, 0.973f);  glVertex2f(0.401f, 0.973f);
                glVertex2f(0.19f, 0.968f);  glVertex2f(0.1925f, 0.968f);  glVertex2f(0.1925f, 0.972f);  glVertex2f(0.19f, 0.972f);
                glVertex2f(0.379f, 0.958f);  glVertex2f(0.3815f, 0.958f);  glVertex2f(0.3815f, 0.962f);  glVertex2f(0.379f, 0.962f);
                glVertex2f(0.752f, 0.957f);  glVertex2f(0.7545f, 0.957f);  glVertex2f(0.7545f, 0.961f);  glVertex2f(0.752f, 0.961f);
                glVertex2f(0.158f, 0.956f);  glVertex2f(0.1605f, 0.956f);  glVertex2f(0.1605f, 0.96f);  glVertex2f(0.158f, 0.96f);
                glVertex2f(-0.751f, 0.95f);  glVertex2f(-0.7485f, 0.95f);  glVertex2f(-0.7485f, 0.954f);  glVertex2f(-0.751f, 0.954f);
                glVertex2f(0.46f, 0.949f);  glVertex2f(0.4625f, 0.949f);  glVertex2f(0.4625f, 0.953f);  glVertex2f(0.46f, 0.953f);
                glVertex2f(0.695f, 0.949f);  glVertex2f(0.6975f, 0.949f);  glVertex2f(0.6975f, 0.953f);  glVertex2f(0.695f, 0.953f);
                glVertex2f(0.232f, 0.934f);  glVertex2f(0.2345f, 0.934f);  glVertex2f(0.2345f, 0.938f);  glVertex2f(0.232f, 0.938f);
                glVertex2f(0.315f, 0.934f);  glVertex2f(0.3175f, 0.934f);  glVertex2f(0.3175f, 0.938f);  glVertex2f(0.315f, 0.938f);
                glVertex2f(0.519f, 0.932f);  glVertex2f(0.5215f, 0.932f);  glVertex2f(0.5215f, 0.936f);  glVertex2f(0.519f, 0.936f);
                glVertex2f(-0.539f, 0.929f);  glVertex2f(-0.5365f, 0.929f);  glVertex2f(-0.5365f, 0.933f);  glVertex2f(-0.539f, 0.933f);
                glVertex2f(0.619f, 0.928f);  glVertex2f(0.6215f, 0.928f);  glVertex2f(0.6215f, 0.932f);  glVertex2f(0.619f, 0.932f);
                glVertex2f(-0.359f, 0.926f);  glVertex2f(-0.3565f, 0.926f);  glVertex2f(-0.3565f, 0.93f);  glVertex2f(-0.359f, 0.93f);
                glVertex2f(0.048f, 0.924f);  glVertex2f(0.0505f, 0.924f);  glVertex2f(0.0505f, 0.928f);  glVertex2f(0.048f, 0.928f);
                glVertex2f(-0.131f, 0.921f);  glVertex2f(-0.1285f, 0.921f);  glVertex2f(-0.1285f, 0.925f);  glVertex2f(-0.131f, 0.925f);
                glVertex2f(-0.296f, 0.915f);  glVertex2f(-0.2935f, 0.915f);  glVertex2f(-0.2935f, 0.919f);  glVertex2f(-0.296f, 0.919f);
                glVertex2f(-0.063f, 0.91f);  glVertex2f(-0.0605f, 0.91f);  glVertex2f(-0.0605f, 0.914f);  glVertex2f(-0.063f, 0.914f);
                glVertex2f(0.095f, 0.908f);  glVertex2f(0.0975f, 0.908f);  glVertex2f(0.0975f, 0.912f);  glVertex2f(0.095f, 0.912f);
                glVertex2f(0.948f, 0.897f);  glVertex2f(0.9505f, 0.897f);  glVertex2f(0.9505f, 0.901f);  glVertex2f(0.948f, 0.901f);
                glVertex2f(-0.914f, 0.891f);  glVertex2f(-0.9115f, 0.891f);  glVertex2f(-0.9115f, 0.895f);  glVertex2f(-0.914f, 0.895f);
                glVertex2f(-0.865f, 0.89f);  glVertex2f(-0.8625f, 0.89f);  glVertex2f(-0.8625f, 0.894f);  glVertex2f(-0.865f, 0.894f);
                glVertex2f(-0.465f, 0.888f);  glVertex2f(-0.4625f, 0.888f);  glVertex2f(-0.4625f, 0.892f);  glVertex2f(-0.465f, 0.892f);
                glVertex2f(-0.329f, 0.886f);  glVertex2f(-0.3265f, 0.886f);  glVertex2f(-0.3265f, 0.89f);  glVertex2f(-0.329f, 0.89f);
                glVertex2f(0.433f, 0.885f);  glVertex2f(0.4355f, 0.885f);  glVertex2f(0.4355f, 0.889f);  glVertex2f(0.433f, 0.889f);
                glVertex2f(-0.431f, 0.882f);  glVertex2f(-0.4285f, 0.882f);  glVertex2f(-0.4285f, 0.886f);  glVertex2f(-0.431f, 0.886f);
                glVertex2f(-0.229f, 0.88f);  glVertex2f(-0.2265f, 0.88f);  glVertex2f(-0.2265f, 0.884f);  glVertex2f(-0.229f, 0.884f);
                glVertex2f(0.459f, 0.87f);  glVertex2f(0.4615f, 0.87f);  glVertex2f(0.4615f, 0.874f);  glVertex2f(0.459f, 0.874f);
                glVertex2f(0.548f, 0.87f);  glVertex2f(0.5505f, 0.87f);  glVertex2f(0.5505f, 0.874f);  glVertex2f(0.548f, 0.874f);
                glVertex2f(-0.979f, 0.863f);  glVertex2f(-0.9765f, 0.863f);  glVertex2f(-0.9765f, 0.867f);  glVertex2f(-0.979f, 0.867f);
                glVertex2f(0.023f, 0.863f);  glVertex2f(0.0255f, 0.863f);  glVertex2f(0.0255f, 0.867f);  glVertex2f(0.023f, 0.867f);
                glVertex2f(0.115f, 0.863f);  glVertex2f(0.1175f, 0.863f);  glVertex2f(0.1175f, 0.867f);  glVertex2f(0.115f, 0.867f);
                glVertex2f(0.915f, 0.861f);  glVertex2f(0.9175f, 0.861f);  glVertex2f(0.9175f, 0.865f);  glVertex2f(0.915f, 0.865f);
                glVertex2f(-0.342f, 0.855f);  glVertex2f(-0.3395f, 0.855f);  glVertex2f(-0.3395f, 0.859f);  glVertex2f(-0.342f, 0.859f);
                glVertex2f(-0.756f, 0.851f);  glVertex2f(-0.7535f, 0.851f);  glVertex2f(-0.7535f, 0.855f);  glVertex2f(-0.756f, 0.855f);
                glVertex2f(0.8f, 0.846f);  glVertex2f(0.8025f, 0.846f);  glVertex2f(0.8025f, 0.85f);  glVertex2f(0.8f, 0.85f);
                glVertex2f(0.702f, 0.834f);  glVertex2f(0.7045f, 0.834f);  glVertex2f(0.7045f, 0.838f);  glVertex2f(0.702f, 0.838f);
                glVertex2f(-0.104f, 0.832f);  glVertex2f(-0.1015f, 0.832f);  glVertex2f(-0.1015f, 0.836f);  glVertex2f(-0.104f, 0.836f);
                glVertex2f(0.639f, 0.821f);  glVertex2f(0.6415f, 0.821f);  glVertex2f(0.6415f, 0.825f);  glVertex2f(0.639f, 0.825f);
                glVertex2f(-0.795f, 0.818f);  glVertex2f(-0.7925f, 0.818f);  glVertex2f(-0.7925f, 0.822f);  glVertex2f(-0.795f, 0.822f);
                glVertex2f(0.803f, 0.804f);  glVertex2f(0.8055f, 0.804f);  glVertex2f(0.8055f, 0.808f);  glVertex2f(0.803f, 0.808f);
                glVertex2f(-0.128f, 0.802f);  glVertex2f(-0.1255f, 0.802f);  glVertex2f(-0.1255f, 0.806f);  glVertex2f(-0.128f, 0.806f);
                glVertex2f(-0.859f, 0.794f);  glVertex2f(-0.8565f, 0.794f);  glVertex2f(-0.8565f, 0.798f);  glVertex2f(-0.859f, 0.798f);
                glVertex2f(-0.027f, 0.794f);  glVertex2f(-0.0245f, 0.794f);  glVertex2f(-0.0245f, 0.798f);  glVertex2f(-0.027f, 0.798f);
                glVertex2f(-0.582f, 0.779f);  glVertex2f(-0.5795f, 0.779f);  glVertex2f(-0.5795f, 0.783f);  glVertex2f(-0.582f, 0.783f);
                glVertex2f(-0.515f, 0.778f);  glVertex2f(-0.5125f, 0.778f);  glVertex2f(-0.5125f, 0.782f);  glVertex2f(-0.515f, 0.782f);
                glVertex2f(-0.271f, 0.768f);  glVertex2f(-0.2685f, 0.768f);  glVertex2f(-0.2685f, 0.772f);  glVertex2f(-0.271f, 0.772f);
                glVertex2f(-0.803f, 0.767f);  glVertex2f(-0.8005f, 0.767f);  glVertex2f(-0.8005f, 0.771f);  glVertex2f(-0.803f, 0.771f);
                glVertex2f(0.233f, 0.763f);  glVertex2f(0.2355f, 0.763f);  glVertex2f(0.2355f, 0.767f);  glVertex2f(0.233f, 0.767f);
                glVertex2f(-0.949f, 0.759f);  glVertex2f(-0.9465f, 0.759f);  glVertex2f(-0.9465f, 0.763f);  glVertex2f(-0.949f, 0.763f);
                glVertex2f(-0.201f, 0.755f);  glVertex2f(-0.1985f, 0.755f);  glVertex2f(-0.1985f, 0.759f);  glVertex2f(-0.201f, 0.759f);
                glVertex2f(0.506f, 0.754f);  glVertex2f(0.5085f, 0.754f);  glVertex2f(0.5085f, 0.758f);  glVertex2f(0.506f, 0.758f);
                glVertex2f(0.601f, 0.754f);  glVertex2f(0.6035f, 0.754f);  glVertex2f(0.6035f, 0.758f);  glVertex2f(0.601f, 0.758f);
                glVertex2f(-0.381f, 0.75f);  glVertex2f(-0.3785f, 0.75f);  glVertex2f(-0.3785f, 0.754f);  glVertex2f(-0.381f, 0.754f);
                glVertex2f(0.869f, 0.744f);  glVertex2f(0.8715f, 0.744f);  glVertex2f(0.8715f, 0.748f);  glVertex2f(0.869f, 0.748f);
                glVertex2f(0.362f, 0.743f);  glVertex2f(0.3645f, 0.743f);  glVertex2f(0.3645f, 0.747f);  glVertex2f(0.362f, 0.747f);
                glVertex2f(0.713f, 0.735f);  glVertex2f(0.7155f, 0.735f);  glVertex2f(0.7155f, 0.739f);  glVertex2f(0.713f, 0.739f);
                glVertex2f(0.729f, 0.732f);  glVertex2f(0.7315f, 0.732f);  glVertex2f(0.7315f, 0.736f);  glVertex2f(0.729f, 0.736f);
                glVertex2f(-0.361f, 0.72f);  glVertex2f(-0.3585f, 0.72f);  glVertex2f(-0.3585f, 0.724f);  glVertex2f(-0.361f, 0.724f);
                glVertex2f(0.414f, 0.713f);  glVertex2f(0.4165f, 0.713f);  glVertex2f(0.4165f, 0.717f);  glVertex2f(0.414f, 0.717f);
                glVertex2f(-0.637f, 0.71f);  glVertex2f(-0.6345f, 0.71f);  glVertex2f(-0.6345f, 0.714f);  glVertex2f(-0.637f, 0.714f);
                glVertex2f(0.995f, 0.71f);  glVertex2f(0.9975f, 0.71f);  glVertex2f(0.9975f, 0.714f);  glVertex2f(0.995f, 0.714f);
                glVertex2f(-0.19f, 0.709f);  glVertex2f(-0.1875f, 0.709f);  glVertex2f(-0.1875f, 0.713f);  glVertex2f(-0.19f, 0.713f);
                glVertex2f(-0.712f, 0.708f);  glVertex2f(-0.7095f, 0.708f);  glVertex2f(-0.7095f, 0.712f);  glVertex2f(-0.712f, 0.712f);
                glVertex2f(0.26f, 0.702f);  glVertex2f(0.2625f, 0.702f);  glVertex2f(0.2625f, 0.706f);  glVertex2f(0.26f, 0.706f);
                glVertex2f(0.859f, 0.702f);  glVertex2f(0.8615f, 0.702f);  glVertex2f(0.8615f, 0.706f);  glVertex2f(0.859f, 0.706f);
                glVertex2f(0.582f, 0.688f);  glVertex2f(0.5845f, 0.688f);  glVertex2f(0.5845f, 0.692f);  glVertex2f(0.582f, 0.692f);
                glVertex2f(-0.802f, 0.685f);  glVertex2f(-0.7995f, 0.685f);  glVertex2f(-0.7995f, 0.689f);  glVertex2f(-0.802f, 0.689f);
                glVertex2f(0.459f, 0.685f);  glVertex2f(0.4615f, 0.685f);  glVertex2f(0.4615f, 0.689f);  glVertex2f(0.459f, 0.689f);
                glVertex2f(0.751f, 0.684f);  glVertex2f(0.7535f, 0.684f);  glVertex2f(0.7535f, 0.688f);  glVertex2f(0.751f, 0.688f);
                glVertex2f(0.355f, 0.677f);  glVertex2f(0.3575f, 0.677f);  glVertex2f(0.3575f, 0.681f);  glVertex2f(0.355f, 0.681f);
                glVertex2f(-0.297f, 0.672f);  glVertex2f(-0.2945f, 0.672f);  glVertex2f(-0.2945f, 0.676f);  glVertex2f(-0.297f, 0.676f);
                glVertex2f(-0.274f, 0.668f);  glVertex2f(-0.2715f, 0.668f);  glVertex2f(-0.2715f, 0.672f);  glVertex2f(-0.274f, 0.672f);
                glVertex2f(-0.76f, 0.667f);  glVertex2f(-0.7575f, 0.667f);  glVertex2f(-0.7575f, 0.671f);  glVertex2f(-0.76f, 0.671f);
                glVertex2f(-0.521f, 0.666f);  glVertex2f(-0.5185f, 0.666f);  glVertex2f(-0.5185f, 0.67f);  glVertex2f(-0.521f, 0.67f);
                glVertex2f(0.042f, 0.659f);  glVertex2f(0.0445f, 0.659f);  glVertex2f(0.0445f, 0.663f);  glVertex2f(0.042f, 0.663f);
                glVertex2f(-0.929f, 0.65f);  glVertex2f(-0.9265f, 0.65f);  glVertex2f(-0.9265f, 0.654f);  glVertex2f(-0.929f, 0.654f);
                glVertex2f(0.511f, 0.647f);  glVertex2f(0.5135f, 0.647f);  glVertex2f(0.5135f, 0.651f);  glVertex2f(0.511f, 0.651f);
                glVertex2f(-0.132f, 0.645f);  glVertex2f(-0.1295f, 0.645f);  glVertex2f(-0.1295f, 0.649f);  glVertex2f(-0.132f, 0.649f);
                glVertex2f(-0.818f, 0.629f);  glVertex2f(-0.8155f, 0.629f);  glVertex2f(-0.8155f, 0.633f);  glVertex2f(-0.818f, 0.633f);
                glVertex2f(-0.416f, 0.625f);  glVertex2f(-0.4135f, 0.625f);  glVertex2f(-0.4135f, 0.629f);  glVertex2f(-0.416f, 0.629f);
                glVertex2f(-0.06f, 0.622f);  glVertex2f(-0.0575f, 0.622f);  glVertex2f(-0.0575f, 0.626f);  glVertex2f(-0.06f, 0.626f);
                glVertex2f(-0.926f, 0.615f);  glVertex2f(-0.9235f, 0.615f);  glVertex2f(-0.9235f, 0.619f);  glVertex2f(-0.926f, 0.619f);
                glVertex2f(0.948f, 0.612f);  glVertex2f(0.9505f, 0.612f);  glVertex2f(0.9505f, 0.616f);  glVertex2f(0.948f, 0.616f);
                glVertex2f(-0.736f, 0.607f);  glVertex2f(-0.7335f, 0.607f);  glVertex2f(-0.7335f, 0.611f);  glVertex2f(-0.736f, 0.611f);
                glVertex2f(0.052f, 0.603f);  glVertex2f(0.0545f, 0.603f);  glVertex2f(0.0545f, 0.607f);  glVertex2f(0.052f, 0.607f);
                glVertex2f(-0.549f, 0.591f);  glVertex2f(-0.5465f, 0.591f);  glVertex2f(-0.5465f, 0.595f);  glVertex2f(-0.549f, 0.595f);
                glVertex2f(0.448f, 0.59f);  glVertex2f(0.4505f, 0.59f);  glVertex2f(0.4505f, 0.594f);  glVertex2f(0.448f, 0.594f);
                glVertex2f(-0.575f, 0.589f);  glVertex2f(-0.5725f, 0.589f);  glVertex2f(-0.5725f, 0.593f);  glVertex2f(-0.575f, 0.593f);
                glVertex2f(0.602f, 0.583f);  glVertex2f(0.6045f, 0.583f);  glVertex2f(0.6045f, 0.587f);  glVertex2f(0.602f, 0.587f);
                glVertex2f(-0.183f, 0.58f);  glVertex2f(-0.1805f, 0.58f);  glVertex2f(-0.1805f, 0.584f);  glVertex2f(-0.183f, 0.584f);
                glVertex2f(-0.643f, 0.579f);  glVertex2f(-0.6405f, 0.579f);  glVertex2f(-0.6405f, 0.583f);  glVertex2f(-0.643f, 0.583f);
                glVertex2f(0.183f, 0.578f);  glVertex2f(0.1855f, 0.578f);  glVertex2f(0.1855f, 0.582f);  glVertex2f(0.183f, 0.582f);
                glVertex2f(0.842f, 0.577f);  glVertex2f(0.8445f, 0.577f);  glVertex2f(0.8445f, 0.581f);  glVertex2f(0.842f, 0.581f);
                glVertex2f(-0.679f, 0.575f);  glVertex2f(-0.6765f, 0.575f);  glVertex2f(-0.6765f, 0.579f);  glVertex2f(-0.679f, 0.579f);
                glVertex2f(0.742f, 0.574f);  glVertex2f(0.7445f, 0.574f);  glVertex2f(0.7445f, 0.578f);  glVertex2f(0.742f, 0.578f);
                glVertex2f(-0.04f, 0.565f);  glVertex2f(-0.0375f, 0.565f);  glVertex2f(-0.0375f, 0.569f);  glVertex2f(-0.04f, 0.569f);
                glVertex2f(0.698f, 0.558f);  glVertex2f(0.7005f, 0.558f);  glVertex2f(0.7005f, 0.562f);  glVertex2f(0.698f, 0.562f);
                glVertex2f(-0.339f, 0.538f);  glVertex2f(-0.3365f, 0.538f);  glVertex2f(-0.3365f, 0.542f);  glVertex2f(-0.339f, 0.542f);
                glVertex2f(0.244f, 0.537f);  glVertex2f(0.2465f, 0.537f);  glVertex2f(0.2465f, 0.541f);  glVertex2f(0.244f, 0.541f);
                glVertex2f(-0.659f, 0.533f);  glVertex2f(-0.6565f, 0.533f);  glVertex2f(-0.6565f, 0.537f);  glVertex2f(-0.659f, 0.537f);
                glVertex2f(-0.492f, 0.531f);  glVertex2f(-0.4895f, 0.531f);  glVertex2f(-0.4895f, 0.535f);  glVertex2f(-0.492f, 0.535f);
                glVertex2f(-0.125f, 0.528f);  glVertex2f(-0.1225f, 0.528f);  glVertex2f(-0.1225f, 0.532f);  glVertex2f(-0.125f, 0.532f);
                glVertex2f(-0.255f, 0.524f);  glVertex2f(-0.2525f, 0.524f);  glVertex2f(-0.2525f, 0.528f);  glVertex2f(-0.255f, 0.528f);
                glVertex2f(0.045f, 0.521f);  glVertex2f(0.0475f, 0.521f);  glVertex2f(0.0475f, 0.525f);  glVertex2f(0.045f, 0.525f);
                glVertex2f(-0.67f, 0.516f);  glVertex2f(-0.6675f, 0.516f);  glVertex2f(-0.6675f, 0.52f);  glVertex2f(-0.67f, 0.52f);
                glVertex2f(-0.814f, 0.51f);  glVertex2f(-0.8115f, 0.51f);  glVertex2f(-0.8115f, 0.514f);  glVertex2f(-0.814f, 0.514f);
                glVertex2f(-0.976f, 0.506f);  glVertex2f(-0.9735f, 0.506f);  glVertex2f(-0.9735f, 0.51f);  glVertex2f(-0.976f, 0.51f);
                glVertex2f(-0.882f, 0.502f);  glVertex2f(-0.8795f, 0.502f);  glVertex2f(-0.8795f, 0.506f);  glVertex2f(-0.882f, 0.506f);
                glVertex2f(0.118f, 0.502f);  glVertex2f(0.1205f, 0.502f);  glVertex2f(0.1205f, 0.506f);  glVertex2f(0.118f, 0.506f);
                glVertex2f(-0.925f, 0.495f);  glVertex2f(-0.9225f, 0.495f);  glVertex2f(-0.9225f, 0.499f);  glVertex2f(-0.925f, 0.499f);
                glVertex2f(-0.402f, 0.493f);  glVertex2f(-0.3995f, 0.493f);  glVertex2f(-0.3995f, 0.497f);  glVertex2f(-0.402f, 0.497f);
                glVertex2f(0.406f, 0.486f);  glVertex2f(0.4085f, 0.486f);  glVertex2f(0.4085f, 0.49f);  glVertex2f(0.406f, 0.49f);
                glVertex2f(-0.588f, 0.485f);  glVertex2f(-0.5855f, 0.485f);  glVertex2f(-0.5855f, 0.489f);  glVertex2f(-0.588f, 0.489f);
                glVertex2f(0.318f, 0.484f);  glVertex2f(0.3205f, 0.484f);  glVertex2f(0.3205f, 0.488f);  glVertex2f(0.318f, 0.488f);
                glVertex2f(-0.048f, 0.481f);  glVertex2f(-0.0455f, 0.481f);  glVertex2f(-0.0455f, 0.485f);  glVertex2f(-0.048f, 0.485f);
                glVertex2f(0.789f, 0.479f);  glVertex2f(0.7915f, 0.479f);  glVertex2f(0.7915f, 0.483f);  glVertex2f(0.789f, 0.483f);
                glVertex2f(0.217f, 0.477f);  glVertex2f(0.2195f, 0.477f);  glVertex2f(0.2195f, 0.481f);  glVertex2f(0.217f, 0.481f);
                glVertex2f(-0.314f, 0.473f);  glVertex2f(-0.3115f, 0.473f);  glVertex2f(-0.3115f, 0.477f);  glVertex2f(-0.314f, 0.477f);
                glVertex2f(0.247f, 0.456f);  glVertex2f(0.2495f, 0.456f);  glVertex2f(0.2495f, 0.46f);  glVertex2f(0.247f, 0.46f);
                glVertex2f(-0.76f, 0.448f);  glVertex2f(-0.7575f, 0.448f);  glVertex2f(-0.7575f, 0.452f);  glVertex2f(-0.76f, 0.452f);
                glVertex2f(0.525f, 0.446f);  glVertex2f(0.5275f, 0.446f);  glVertex2f(0.5275f, 0.45f);  glVertex2f(0.525f, 0.45f);
                glVertex2f(-0.356f, 0.442f);  glVertex2f(-0.3535f, 0.442f);  glVertex2f(-0.3535f, 0.446f);  glVertex2f(-0.356f, 0.446f);
                glVertex2f(0.67f, 0.441f);  glVertex2f(0.6725f, 0.441f);  glVertex2f(0.6725f, 0.445f);  glVertex2f(0.67f, 0.445f);
                glVertex2f(0.762f, 0.441f);  glVertex2f(0.7645f, 0.441f);  glVertex2f(0.7645f, 0.445f);  glVertex2f(0.762f, 0.445f);
                glVertex2f(0.623f, 0.439f);  glVertex2f(0.6255f, 0.439f);  glVertex2f(0.6255f, 0.443f);  glVertex2f(0.623f, 0.443f);
                glVertex2f(-0.039f, 0.438f);  glVertex2f(-0.0365f, 0.438f);  glVertex2f(-0.0365f, 0.442f);  glVertex2f(-0.039f, 0.442f);
                glVertex2f(-0.402f, 0.428f);  glVertex2f(-0.3995f, 0.428f);  glVertex2f(-0.3995f, 0.432f);  glVertex2f(-0.402f, 0.432f);
                glVertex2f(-0.928f, 0.423f);  glVertex2f(-0.9255f, 0.423f);  glVertex2f(-0.9255f, 0.427f);  glVertex2f(-0.928f, 0.427f);
                glVertex2f(-0.294f, 0.414f);  glVertex2f(-0.2915f, 0.414f);  glVertex2f(-0.2915f, 0.418f);  glVertex2f(-0.294f, 0.418f);
                glVertex2f(0.155f, 0.413f);  glVertex2f(0.1575f, 0.413f);  glVertex2f(0.1575f, 0.417f);  glVertex2f(0.155f, 0.417f);
                glVertex2f(-0.837f, 0.407f);  glVertex2f(-0.8345f, 0.407f);  glVertex2f(-0.8345f, 0.411f);  glVertex2f(-0.837f, 0.411f);
                glVertex2f(-0.634f, 0.403f);  glVertex2f(-0.6315f, 0.403f);  glVertex2f(-0.6315f, 0.407f);  glVertex2f(-0.634f, 0.407f);
                glVertex2f(0.182f, 0.403f);  glVertex2f(0.1845f, 0.403f);  glVertex2f(0.1845f, 0.407f);  glVertex2f(0.182f, 0.407f);
                glVertex2f(-0.127f, 0.4f);  glVertex2f(-0.1245f, 0.4f);  glVertex2f(-0.1245f, 0.404f);  glVertex2f(-0.127f, 0.404f);
                glVertex2f(-0.789f, 0.386f);  glVertex2f(-0.7865f, 0.386f);  glVertex2f(-0.7865f, 0.39f);  glVertex2f(-0.789f, 0.39f);
                glVertex2f(-0.996f, 0.384f);  glVertex2f(-0.9935f, 0.384f);  glVertex2f(-0.9935f, 0.388f);  glVertex2f(-0.996f, 0.388f);
                glVertex2f(0.027f, 0.384f);  glVertex2f(0.0295f, 0.384f);  glVertex2f(0.0295f, 0.388f);  glVertex2f(0.027f, 0.388f);
                glVertex2f(-0.523f, 0.382f);  glVertex2f(-0.5205f, 0.382f);  glVertex2f(-0.5205f, 0.386f);  glVertex2f(-0.523f, 0.386f);
                glVertex2f(0.452f, 0.378f);  glVertex2f(0.4545f, 0.378f);  glVertex2f(0.4545f, 0.382f);  glVertex2f(0.452f, 0.382f);
                glVertex2f(-0.249f, 0.365f);  glVertex2f(-0.2465f, 0.365f);  glVertex2f(-0.2465f, 0.369f);  glVertex2f(-0.249f, 0.369f);
                glVertex2f(0.968f, 0.361f);  glVertex2f(0.9705f, 0.361f);  glVertex2f(0.9705f, 0.365f);  glVertex2f(0.968f, 0.365f);
                glVertex2f(0.765f, 0.357f);  glVertex2f(0.7675f, 0.357f);  glVertex2f(0.7675f, 0.361f);  glVertex2f(0.765f, 0.361f);
                glVertex2f(0.92f, 0.357f);  glVertex2f(0.9225f, 0.357f);  glVertex2f(0.9225f, 0.361f);  glVertex2f(0.92f, 0.361f);
                glVertex2f(-0.346f, 0.356f);  glVertex2f(-0.3435f, 0.356f);  glVertex2f(-0.3435f, 0.36f);  glVertex2f(-0.346f, 0.36f);
                glVertex2f(0.045f, 0.356f);  glVertex2f(0.0475f, 0.356f);  glVertex2f(0.0475f, 0.36f);  glVertex2f(0.045f, 0.36f);
                glVertex2f(0.123f, 0.353f);  glVertex2f(0.1255f, 0.353f);  glVertex2f(0.1255f, 0.357f);  glVertex2f(0.123f, 0.357f);
                glVertex2f(-0.837f, 0.348f);  glVertex2f(-0.8345f, 0.348f);  glVertex2f(-0.8345f, 0.352f);  glVertex2f(-0.837f, 0.352f);
                glVertex2f(0.584f, 0.346f);  glVertex2f(0.5865f, 0.346f);  glVertex2f(0.5865f, 0.35f);  glVertex2f(0.584f, 0.35f);
                glVertex2f(0.641f, 0.344f);  glVertex2f(0.6435f, 0.344f);  glVertex2f(0.6435f, 0.348f);  glVertex2f(0.641f, 0.348f);
                glVertex2f(-0.1f, 0.338f);  glVertex2f(-0.0975f, 0.338f);  glVertex2f(-0.0975f, 0.342f);  glVertex2f(-0.1f, 0.342f);
                glVertex2f(0.24f, 0.338f);  glVertex2f(0.2425f, 0.338f);  glVertex2f(0.2425f, 0.342f);  glVertex2f(0.24f, 0.342f);
                glVertex2f(0.347f, 0.335f);  glVertex2f(0.3495f, 0.335f);  glVertex2f(0.3495f, 0.339f);  glVertex2f(0.347f, 0.339f);
                glVertex2f(-0.404f, 0.334f);  glVertex2f(-0.4015f, 0.334f);  glVertex2f(-0.4015f, 0.338f);  glVertex2f(-0.404f, 0.338f);
                glVertex2f(-0.748f, 0.333f);  glVertex2f(-0.7455f, 0.333f);  glVertex2f(-0.7455f, 0.337f);  glVertex2f(-0.748f, 0.337f);
                glVertex2f(0.8f, 0.332f);  glVertex2f(0.8025f, 0.332f);  glVertex2f(0.8025f, 0.336f);  glVertex2f(0.8f, 0.336f);
                glVertex2f(0.41f, 0.319f);  glVertex2f(0.4125f, 0.319f);  glVertex2f(0.4125f, 0.323f);  glVertex2f(0.41f, 0.323f);
                glVertex2f(0.849f, 0.316f);  glVertex2f(0.8515f, 0.316f);  glVertex2f(0.8515f, 0.32f);  glVertex2f(0.849f, 0.32f);
                glVertex2f(0.187f, 0.314f);  glVertex2f(0.1895f, 0.314f);  glVertex2f(0.1895f, 0.318f);  glVertex2f(0.187f, 0.318f);
                glVertex2f(-0.519f, 0.311f);  glVertex2f(-0.5165f, 0.311f);  glVertex2f(-0.5165f, 0.315f);  glVertex2f(-0.519f, 0.315f);
                glVertex2f(-0.975f, 0.306f);  glVertex2f(-0.9725f, 0.306f);  glVertex2f(-0.9725f, 0.31f);  glVertex2f(-0.975f, 0.31f);
                glVertex2f(0.486f, 0.301f);  glVertex2f(0.4885f, 0.301f);  glVertex2f(0.4885f, 0.305f);  glVertex2f(0.486f, 0.305f);
                glVertex2f(-0.936f, 0.297f);  glVertex2f(-0.9335f, 0.297f);  glVertex2f(-0.9335f, 0.301f);  glVertex2f(-0.936f, 0.301f);
                glVertex2f(-0.588f, 0.294f);  glVertex2f(-0.5855f, 0.294f);  glVertex2f(-0.5855f, 0.298f);  glVertex2f(-0.588f, 0.298f);
                glVertex2f(0.519f, 0.28f);  glVertex2f(0.5215f, 0.28f);  glVertex2f(0.5215f, 0.284f);  glVertex2f(0.519f, 0.284f);
                glVertex2f(0.86f, 0.278f);  glVertex2f(0.8625f, 0.278f);  glVertex2f(0.8625f, 0.282f);  glVertex2f(0.86f, 0.282f);
                glVertex2f(-0.846f, 0.276f);  glVertex2f(-0.8435f, 0.276f);  glVertex2f(-0.8435f, 0.28f);  glVertex2f(-0.846f, 0.28f);
                glVertex2f(0.628f, 0.276f);  glVertex2f(0.6305f, 0.276f);  glVertex2f(0.6305f, 0.28f);  glVertex2f(0.628f, 0.28f);
                glVertex2f(0.985f, 0.272f);  glVertex2f(0.9875f, 0.272f);  glVertex2f(0.9875f, 0.276f);  glVertex2f(0.985f, 0.276f);
                glVertex2f(-0.925f, 0.266f);  glVertex2f(-0.9225f, 0.266f);  glVertex2f(-0.9225f, 0.27f);  glVertex2f(-0.925f, 0.27f);
                glVertex2f(-0.299f, 0.261f);  glVertex2f(-0.2965f, 0.261f);  glVertex2f(-0.2965f, 0.265f);  glVertex2f(-0.299f, 0.265f);
                glVertex2f(0.57f, 0.261f);  glVertex2f(0.5725f, 0.261f);  glVertex2f(0.5725f, 0.265f);  glVertex2f(0.57f, 0.265f);
                glVertex2f(0.23f, 0.259f);  glVertex2f(0.2325f, 0.259f);  glVertex2f(0.2325f, 0.263f);  glVertex2f(0.23f, 0.263f);
                glVertex2f(-0.215f, 0.251f);  glVertex2f(-0.2125f, 0.251f);  glVertex2f(-0.2125f, 0.255f);  glVertex2f(-0.215f, 0.255f);
                glVertex2f(0.143f, 0.245f);  glVertex2f(0.1455f, 0.245f);  glVertex2f(0.1455f, 0.249f);  glVertex2f(0.143f, 0.249f);
                glVertex2f(0.051f, 0.244f);  glVertex2f(0.0535f, 0.244f);  glVertex2f(0.0535f, 0.248f);  glVertex2f(0.051f, 0.248f);
                glVertex2f(-0.714f, 0.237f);  glVertex2f(-0.7115f, 0.237f);  glVertex2f(-0.7115f, 0.241f);  glVertex2f(-0.714f, 0.241f);
                glVertex2f(0.474f, 0.237f);  glVertex2f(0.4765f, 0.237f);  glVertex2f(0.4765f, 0.241f);  glVertex2f(0.474f, 0.241f);
                glVertex2f(-0.268f, 0.224f);  glVertex2f(-0.2655f, 0.224f);  glVertex2f(-0.2655f, 0.228f);  glVertex2f(-0.268f, 0.228f);
                glVertex2f(-0.068f, 0.221f);  glVertex2f(-0.0655f, 0.221f);  glVertex2f(-0.0655f, 0.225f);  glVertex2f(-0.068f, 0.225f);
                glVertex2f(0.672f, 0.22f);  glVertex2f(0.6745f, 0.22f);  glVertex2f(0.6745f, 0.224f);  glVertex2f(0.672f, 0.224f);
                glVertex2f(0.816f, 0.214f);  glVertex2f(0.8185f, 0.214f);  glVertex2f(0.8185f, 0.218f);  glVertex2f(0.816f, 0.218f);
                glVertex2f(-0.971f, 0.211f);  glVertex2f(-0.9685f, 0.211f);  glVertex2f(-0.9685f, 0.215f);  glVertex2f(-0.971f, 0.215f);
                glVertex2f(0.403f, 0.205f);  glVertex2f(0.4055f, 0.205f);  glVertex2f(0.4055f, 0.209f);  glVertex2f(0.403f, 0.209f);
                glVertex2f(0.757f, 0.202f);  glVertex2f(0.7595f, 0.202f);  glVertex2f(0.7595f, 0.206f);  glVertex2f(0.757f, 0.206f);
                glVertex2f(-0.393f, 0.201f);  glVertex2f(-0.3905f, 0.201f);  glVertex2f(-0.3905f, 0.205f);  glVertex2f(-0.393f, 0.205f);
                glVertex2f(-0.198f, 0.183f);  glVertex2f(-0.1955f, 0.183f);  glVertex2f(-0.1955f, 0.187f);  glVertex2f(-0.198f, 0.187f);
                glVertex2f(-0.706f, 0.18f);  glVertex2f(-0.7035f, 0.18f);  glVertex2f(-0.7035f, 0.184f);  glVertex2f(-0.706f, 0.184f);
                glVertex2f(-0.796f, 0.178f);  glVertex2f(-0.7935f, 0.178f);  glVertex2f(-0.7935f, 0.182f);  glVertex2f(-0.796f, 0.182f);
                glVertex2f(-0.361f, 0.177f);  glVertex2f(-0.3585f, 0.177f);  glVertex2f(-0.3585f, 0.181f);  glVertex2f(-0.361f, 0.181f);
                glVertex2f(0.929f, 0.176f);  glVertex2f(0.9315f, 0.176f);  glVertex2f(0.9315f, 0.18f);  glVertex2f(0.929f, 0.18f);
                glVertex2f(-0.034f, 0.171f);  glVertex2f(-0.0315f, 0.171f);  glVertex2f(-0.0315f, 0.175f);  glVertex2f(-0.034f, 0.175f);
                glVertex2f(-0.439f, 0.165f);  glVertex2f(-0.4365f, 0.165f);  glVertex2f(-0.4365f, 0.169f);  glVertex2f(-0.439f, 0.169f);
                glVertex2f(0.696f, 0.164f);  glVertex2f(0.6985f, 0.164f);  glVertex2f(0.6985f, 0.168f);  glVertex2f(0.696f, 0.168f);
                glVertex2f(0.638f, 0.161f);  glVertex2f(0.6405f, 0.161f);  glVertex2f(0.6405f, 0.165f);  glVertex2f(0.638f, 0.165f);
                glVertex2f(-0.993f, 0.16f);  glVertex2f(-0.9905f, 0.16f);  glVertex2f(-0.9905f, 0.164f);  glVertex2f(-0.993f, 0.164f);
                glVertex2f(-0.059f, 0.159f);  glVertex2f(-0.0565f, 0.159f);  glVertex2f(-0.0565f, 0.163f);  glVertex2f(-0.059f, 0.163f);
                glVertex2f(0.478f, 0.145f);  glVertex2f(0.4805f, 0.145f);  glVertex2f(0.4805f, 0.149f);  glVertex2f(0.478f, 0.149f);
                glVertex2f(0.788f, 0.137f);  glVertex2f(0.7905f, 0.137f);  glVertex2f(0.7905f, 0.141f);  glVertex2f(0.788f, 0.141f);
                glVertex2f(0.733f, 0.136f);  glVertex2f(0.7355f, 0.136f);  glVertex2f(0.7355f, 0.14f);  glVertex2f(0.733f, 0.14f);
                glVertex2f(-0.294f, 0.125f);  glVertex2f(-0.2915f, 0.125f);  glVertex2f(-0.2915f, 0.129f);  glVertex2f(-0.294f, 0.129f);
                glVertex2f(-0.633f, 0.124f);  glVertex2f(-0.6305f, 0.124f);  glVertex2f(-0.6305f, 0.128f);  glVertex2f(-0.633f, 0.128f);
                glVertex2f(0.064f, 0.12f);  glVertex2f(0.0665f, 0.12f);  glVertex2f(0.0665f, 0.124f);  glVertex2f(0.064f, 0.124f);
                glVertex2f(-0.55f, 0.115f);  glVertex2f(-0.5475f, 0.115f);  glVertex2f(-0.5475f, 0.119f);  glVertex2f(-0.55f, 0.119f);
                glVertex2f(-0.449f, 0.114f);  glVertex2f(-0.4465f, 0.114f);  glVertex2f(-0.4465f, 0.118f);  glVertex2f(-0.449f, 0.118f);
                glVertex2f(0.962f, 0.113f);  glVertex2f(0.9645f, 0.113f);  glVertex2f(0.9645f, 0.117f);  glVertex2f(0.962f, 0.117f);
                glVertex2f(-0.301f, 0.103f);  glVertex2f(-0.2985f, 0.103f);  glVertex2f(-0.2985f, 0.107f);  glVertex2f(-0.301f, 0.107f);
                glVertex2f(0.245f, 0.103f);  glVertex2f(0.2475f, 0.103f);  glVertex2f(0.2475f, 0.107f);  glVertex2f(0.245f, 0.107f);
                glVertex2f(-0.47f, 0.087f);  glVertex2f(-0.4675f, 0.087f);  glVertex2f(-0.4675f, 0.091f);  glVertex2f(-0.47f, 0.091f);
                glVertex2f(-0.589f, 0.086f);  glVertex2f(-0.5865f, 0.086f);  glVertex2f(-0.5865f, 0.09f);  glVertex2f(-0.589f, 0.09f);
                glVertex2f(0.784f, 0.084f);  glVertex2f(0.7865f, 0.084f);  glVertex2f(0.7865f, 0.088f);  glVertex2f(0.784f, 0.088f);
                glVertex2f(-0.042f, 0.082f);  glVertex2f(-0.0395f, 0.082f);  glVertex2f(-0.0395f, 0.086f);  glVertex2f(-0.042f, 0.086f);
                glVertex2f(0.374f, 0.082f);  glVertex2f(0.3765f, 0.082f);  glVertex2f(0.3765f, 0.086f);  glVertex2f(0.374f, 0.086f);
                glVertex2f(-0.786f, 0.079f);  glVertex2f(-0.7835f, 0.079f);  glVertex2f(-0.7835f, 0.083f);  glVertex2f(-0.786f, 0.083f);
                glVertex2f(-0.337f, 0.073f);  glVertex2f(-0.3345f, 0.073f);  glVertex2f(-0.3345f, 0.077f);  glVertex2f(-0.337f, 0.077f);
                glVertex2f(-0.064f, 0.07f);  glVertex2f(-0.0615f, 0.07f);  glVertex2f(-0.0615f, 0.074f);  glVertex2f(-0.064f, 0.074f);
                glVertex2f(-0.883f, 0.057f);  glVertex2f(-0.8805f, 0.057f);  glVertex2f(-0.8805f, 0.061f);  glVertex2f(-0.883f, 0.061f);
                glVertex2f(0.003f, 0.056f);  glVertex2f(0.0055f, 0.056f);  glVertex2f(0.0055f, 0.06f);  glVertex2f(0.003f, 0.06f);
                glVertex2f(0.417f, 0.056f);  glVertex2f(0.4195f, 0.056f);  glVertex2f(0.4195f, 0.06f);  glVertex2f(0.417f, 0.06f);
                glVertex2f(0.836f, 0.056f);  glVertex2f(0.8385f, 0.056f);  glVertex2f(0.8385f, 0.06f);  glVertex2f(0.836f, 0.06f);
                glVertex2f(0.084f, 0.042f);  glVertex2f(0.0865f, 0.042f);  glVertex2f(0.0865f, 0.046f);  glVertex2f(0.084f, 0.046f);
                glVertex2f(-0.401f, 0.038f);  glVertex2f(-0.3985f, 0.038f);  glVertex2f(-0.3985f, 0.042f);  glVertex2f(-0.401f, 0.042f);
                glVertex2f(0.964f, 0.036f);  glVertex2f(0.9665f, 0.036f);  glVertex2f(0.9665f, 0.04f);  glVertex2f(0.964f, 0.04f);
                glVertex2f(-0.146f, 0.032f);  glVertex2f(-0.1435f, 0.032f);  glVertex2f(-0.1435f, 0.036f);  glVertex2f(-0.146f, 0.036f);
                glVertex2f(0.57f, 0.026f);  glVertex2f(0.5725f, 0.026f);  glVertex2f(0.5725f, 0.03f);  glVertex2f(0.57f, 0.03f);
            glEnd();
        }

        // Chander charpashe alo
        if (rain == 0) {
            glEnable(GL_LIGHTING);
            for (int k = 5; k >= 1; k--) {
                float t = (6 - k) / 7.0f * rater_alo;
                GLfloat chander_charpash[] = {5.0f * (akash_r + (120 - akash_r) * t) / 255.0f,
                                              5.0f * (akash_g + (130 - akash_g) * t) / 255.0f,
                                              5.0f * (akash_b + (160 - akash_b) * t) / 255.0f, 1.0f};
                glLightModelfv(GL_LIGHT_MODEL_AMBIENT, chander_charpash);
                glBegin(GL_POLYGON);
                for (int angle = 0; angle <= 360; angle++)
                {
                    float rad = angle * 3.1416 / 180;
                    float x = (0.096f + k * 0.03f * (0.4f + 0.6f * rater_alo)) * cos(rad) * 0.625;
                    float y = (0.096f + k * 0.03f * (0.4f + 0.6f * rater_alo)) * sin(rad);
                    glVertex2f(moonX + x, moonY + y);
                }
                glEnd();
            }
            glDisable(GL_LIGHTING);
        }

        // Chand
        glEnable(GL_LIGHTING);
        GLfloat chander_rong[] = {5.0f * 0.96f * (0.55f + 0.45f * rater_alo),
                                  5.0f * 0.95f * (0.55f + 0.45f * rater_alo),
                                  5.0f * 0.82f * (0.55f + 0.45f * rater_alo), 1.0f};
        glLightModelfv(GL_LIGHT_MODEL_AMBIENT, chander_rong);
        if (rain == 0) {
            glBegin(GL_POLYGON);
            for (int angle = 0; angle <= 360; angle++)
            {
                float rad = angle * 3.1416 / 180;
                float x = 0.096f * cos(rad) * 0.625;
                float y = 0.096f * sin(rad);
                glVertex2f(moonX + x, moonY + y);
            }
            glEnd();
        }
        glDisable(GL_LIGHTING);
    }




    // ======================= Pallobi Roy =======================
    // ---------------- Bristir boro megh ----------------
    if (rain == 1) {
        if (night == 0) glColor3f(0.41f, 0.43f, 0.47f);
        else            glColor3f(0.16f, 0.17f, 0.22f);

        // 1st megh (4 ta circle)
        glBegin(GL_POLYGON);
        for (int angle = 0; angle <= 360; angle++)
        {
            float rad = angle * 3.1416 / 180;
            float x = 0.13f * cos(rad) * 0.625;
            float y = 0.13f * sin(rad);
            glVertex2f(-1.05f + x, 0.85f + y);
        }
        glEnd();
        glBegin(GL_POLYGON);
        for (int angle = 0; angle <= 360; angle++)
        {
            float rad = angle * 3.1416 / 180;
            float x = 0.16f * cos(rad) * 0.625;
            float y = 0.16f * sin(rad);
            glVertex2f(-0.95f + x, 0.91f + y);
        }
        glEnd();
        glBegin(GL_POLYGON);
        for (int angle = 0; angle <= 360; angle++)
        {
            float rad = angle * 3.1416 / 180;
            float x = 0.13f * cos(rad) * 0.625;
            float y = 0.13f * sin(rad);
            glVertex2f(-0.85f + x, 0.85f + y);
        }
        glEnd();
        glBegin(GL_POLYGON);
        for (int angle = 0; angle <= 360; angle++)
        {
            float rad = angle * 3.1416 / 180;
            float x = 0.12f * cos(rad) * 0.625;
            float y = 0.12f * sin(rad);
            glVertex2f(-0.95f + x, 0.81f + y);
        }
        glEnd();

        // 2nd megh (4 ta circle)
        glBegin(GL_POLYGON);
        for (int angle = 0; angle <= 360; angle++)
        {
            float rad = angle * 3.1416 / 180;
            float x = 0.13f * cos(rad) * 0.625;
            float y = 0.13f * sin(rad);
            glVertex2f(-0.7f + x, 0.8f + y);
        }
        glEnd();
        glBegin(GL_POLYGON);
        for (int angle = 0; angle <= 360; angle++)
        {
            float rad = angle * 3.1416 / 180;
            float x = 0.16f * cos(rad) * 0.625;
            float y = 0.16f * sin(rad);
            glVertex2f(-0.6f + x, 0.86f + y);
        }
        glEnd();
        glBegin(GL_POLYGON);
        for (int angle = 0; angle <= 360; angle++)
        {
            float rad = angle * 3.1416 / 180;
            float x = 0.13f * cos(rad) * 0.625;
            float y = 0.13f * sin(rad);
            glVertex2f(-0.5f + x, 0.8f + y);
        }
        glEnd();
        glBegin(GL_POLYGON);
        for (int angle = 0; angle <= 360; angle++)
        {
            float rad = angle * 3.1416 / 180;
            float x = 0.12f * cos(rad) * 0.625;
            float y = 0.12f * sin(rad);
            glVertex2f(-0.6f + x, 0.76f + y);
        }
        glEnd();

        // 3rd megh (4 ta circle)
        glBegin(GL_POLYGON);
        for (int angle = 0; angle <= 360; angle++)
        {
            float rad = angle * 3.1416 / 180;
            float x = 0.13f * cos(rad) * 0.625;
            float y = 0.13f * sin(rad);
            glVertex2f(-0.35f + x, 0.86f + y);
        }
        glEnd();
        glBegin(GL_POLYGON);
        for (int angle = 0; angle <= 360; angle++)
        {
            float rad = angle * 3.1416 / 180;
            float x = 0.16f * cos(rad) * 0.625;
            float y = 0.16f * sin(rad);
            glVertex2f(-0.25f + x, 0.92f + y);
        }
        glEnd();
        glBegin(GL_POLYGON);
        for (int angle = 0; angle <= 360; angle++)
        {
            float rad = angle * 3.1416 / 180;
            float x = 0.13f * cos(rad) * 0.625;
            float y = 0.13f * sin(rad);
            glVertex2f(-0.15f + x, 0.86f + y);
        }
        glEnd();
        glBegin(GL_POLYGON);
        for (int angle = 0; angle <= 360; angle++)
        {
            float rad = angle * 3.1416 / 180;
            float x = 0.12f * cos(rad) * 0.625;
            float y = 0.12f * sin(rad);
            glVertex2f(-0.25f + x, 0.82f + y);
        }
        glEnd();

        // 4th megh (4 ta circle)
        glBegin(GL_POLYGON);
        for (int angle = 0; angle <= 360; angle++)
        {
            float rad = angle * 3.1416 / 180;
            float x = 0.13f * cos(rad) * 0.625;
            float y = 0.13f * sin(rad);
            glVertex2f(0.0f + x, 0.8f + y);
        }
        glEnd();
        glBegin(GL_POLYGON);
        for (int angle = 0; angle <= 360; angle++)
        {
            float rad = angle * 3.1416 / 180;
            float x = 0.16f * cos(rad) * 0.625;
            float y = 0.16f * sin(rad);
            glVertex2f(0.1f + x, 0.86f + y);
        }
        glEnd();
        glBegin(GL_POLYGON);
        for (int angle = 0; angle <= 360; angle++)
        {
            float rad = angle * 3.1416 / 180;
            float x = 0.13f * cos(rad) * 0.625;
            float y = 0.13f * sin(rad);
            glVertex2f(0.2f + x, 0.8f + y);
        }
        glEnd();
        glBegin(GL_POLYGON);
        for (int angle = 0; angle <= 360; angle++)
        {
            float rad = angle * 3.1416 / 180;
            float x = 0.12f * cos(rad) * 0.625;
            float y = 0.12f * sin(rad);
            glVertex2f(0.1f + x, 0.76f + y);
        }
        glEnd();

        // 5th megh (4 ta circle)
        glBegin(GL_POLYGON);
        for (int angle = 0; angle <= 360; angle++)
        {
            float rad = angle * 3.1416 / 180;
            float x = 0.13f * cos(rad) * 0.625;
            float y = 0.13f * sin(rad);
            glVertex2f(0.35f + x, 0.85f + y);
        }
        glEnd();
        glBegin(GL_POLYGON);
        for (int angle = 0; angle <= 360; angle++)
        {
            float rad = angle * 3.1416 / 180;
            float x = 0.16f * cos(rad) * 0.625;
            float y = 0.16f * sin(rad);
            glVertex2f(0.45f + x, 0.91f + y);
        }
        glEnd();
        glBegin(GL_POLYGON);
        for (int angle = 0; angle <= 360; angle++)
        {
            float rad = angle * 3.1416 / 180;
            float x = 0.13f * cos(rad) * 0.625;
            float y = 0.13f * sin(rad);
            glVertex2f(0.55f + x, 0.85f + y);
        }
        glEnd();
        glBegin(GL_POLYGON);
        for (int angle = 0; angle <= 360; angle++)
        {
            float rad = angle * 3.1416 / 180;
            float x = 0.12f * cos(rad) * 0.625;
            float y = 0.12f * sin(rad);
            glVertex2f(0.45f + x, 0.81f + y);
        }
        glEnd();

        // 6th megh (4 ta circle)
        glBegin(GL_POLYGON);
        for (int angle = 0; angle <= 360; angle++)
        {
            float rad = angle * 3.1416 / 180;
            float x = 0.13f * cos(rad) * 0.625;
            float y = 0.13f * sin(rad);
            glVertex2f(0.62f + x, 0.72f + y);
        }
        glEnd();
        glBegin(GL_POLYGON);
        for (int angle = 0; angle <= 360; angle++)
        {
            float rad = angle * 3.1416 / 180;
            float x = 0.16f * cos(rad) * 0.625;
            float y = 0.16f * sin(rad);
            glVertex2f(0.72f + x, 0.78f + y);
        }
        glEnd();
        glBegin(GL_POLYGON);
        for (int angle = 0; angle <= 360; angle++)
        {
            float rad = angle * 3.1416 / 180;
            float x = 0.13f * cos(rad) * 0.625;
            float y = 0.13f * sin(rad);
            glVertex2f(0.82f + x, 0.72f + y);
        }
        glEnd();
        glBegin(GL_POLYGON);
        for (int angle = 0; angle <= 360; angle++)
        {
            float rad = angle * 3.1416 / 180;
            float x = 0.12f * cos(rad) * 0.625;
            float y = 0.12f * sin(rad);
            glVertex2f(0.72f + x, 0.68f + y);
        }
        glEnd();

        // 7th megh (4 ta circle)
        glBegin(GL_POLYGON);
        for (int angle = 0; angle <= 360; angle++)
        {
            float rad = angle * 3.1416 / 180;
            float x = 0.13f * cos(rad) * 0.625;
            float y = 0.13f * sin(rad);
            glVertex2f(0.85f + x, 0.85f + y);
        }
        glEnd();
        glBegin(GL_POLYGON);
        for (int angle = 0; angle <= 360; angle++)
        {
            float rad = angle * 3.1416 / 180;
            float x = 0.16f * cos(rad) * 0.625;
            float y = 0.16f * sin(rad);
            glVertex2f(0.95f + x, 0.91f + y);
        }
        glEnd();
        glBegin(GL_POLYGON);
        for (int angle = 0; angle <= 360; angle++)
        {
            float rad = angle * 3.1416 / 180;
            float x = 0.13f * cos(rad) * 0.625;
            float y = 0.13f * sin(rad);
            glVertex2f(1.05f + x, 0.85f + y);
        }
        glEnd();
        glBegin(GL_POLYGON);
        for (int angle = 0; angle <= 360; angle++)
        {
            float rad = angle * 3.1416 / 180;
            float x = 0.12f * cos(rad) * 0.625;
            float y = 0.12f * sin(rad);
            glVertex2f(0.95f + x, 0.81f + y);
        }
        glEnd();

        // Bijli
        if (bijli == 1) {
            glEnable(GL_LIGHTING);
            GLfloat bijlir_alo[] = {5.0f, 5.0f, 5.0f, 1.0f};
            glLightModelfv(GL_LIGHT_MODEL_AMBIENT, bijlir_alo);
            glBegin(GL_LINES);
            // mul bijli
            for (float d = -0.006f; d < 0.007f; d += 0.003f) {
                glVertex2f(bijli_x + d, 0.72f);          glVertex2f(bijli_x - 0.07f + d, 0.62f);
                glVertex2f(bijli_x - 0.07f + d, 0.62f);  glVertex2f(bijli_x + 0.02f + d, 0.56f);
                glVertex2f(bijli_x + 0.02f + d, 0.56f);  glVertex2f(bijli_x - 0.05f + d, 0.46f);
                glVertex2f(bijli_x - 0.05f + d, 0.46f);  glVertex2f(bijli_x + 0.03f + d, 0.4f);
                glVertex2f(bijli_x + 0.03f + d, 0.4f);   glVertex2f(bijli_x - 0.02f + d, 0.3f);
            }
            // 2 ta shakha
            for (float d = -0.003f; d < 0.004f; d += 0.003f) {
                glVertex2f(bijli_x - 0.07f + d, 0.62f);  glVertex2f(bijli_x - 0.13f + d, 0.56f);
                glVertex2f(bijli_x - 0.13f + d, 0.56f);  glVertex2f(bijli_x - 0.12f + d, 0.49f);
                glVertex2f(bijli_x - 0.05f + d, 0.46f);  glVertex2f(bijli_x - 0.11f + d, 0.41f);
                glVertex2f(bijli_x + 0.02f + d, 0.56f);  glVertex2f(bijli_x + 0.08f + d, 0.5f);
            }
            glEnd();
            glDisable(GL_LIGHTING);
        }
    }




    // ======================= Mahir Mohtab Ayman =======================
    // ---------------- Shobcheye dure halka pahar ----------------
    if (night == 0) glColor3f(0.47f, 0.69f, 0.59f);
    else            glColor3f(0.11f, 0.19f, 0.18f);
    glBegin(GL_TRIANGLES);
        glVertex2f(-0.75f, -0.064f);  glVertex2f(0.15f, -0.064f);  glVertex2f(-0.3f, 0.64f);
        glVertex2f(0.0f, -0.064f);    glVertex2f(0.8f, -0.064f);   glVertex2f(0.4f, 0.6f);
        glVertex2f(0.6f, -0.064f);    glVertex2f(1.3f, -0.064f);   glVertex2f(1.0f, 0.5f);
    glEnd();

    // ---------------- Pichoner 3 ta pahar ----------------
    if (night == 0) glColor3f(0.3f, 0.6f, 0.3f);
    else            glColor3f(0.1f, 0.24f, 0.12f);
    glBegin(GL_TRIANGLES);
        glVertex2f(-1.15f, -0.064f);
        glVertex2f(-0.1f, -0.064f);
        glVertex2f(-0.625f, 0.52f);
    glEnd();
    if (night == 0) glColor3f(0.22f, 0.5f, 0.22f);
    else            glColor3f(0.08f, 0.19f, 0.09f);
    glBegin(GL_TRIANGLES);
        glVertex2f(-0.425f, -0.064f);
        glVertex2f(0.525f, -0.064f);
        glVertex2f(0.05f, 0.4f);
    glEnd();
    if (night == 0) glColor3f(0.3f, 0.6f, 0.3f);
    else            glColor3f(0.1f, 0.24f, 0.12f);
    glBegin(GL_TRIANGLES);
        glVertex2f(0.25f, -0.064f);
        glVertex2f(1.2f, -0.064f);
        glVertex2f(0.725f, 0.56f);
    glEnd();




    // ======================= Pallobi Roy =======================
    // ---------------- Akashe pakhi ----------------
    if (night == 0 && rain == 0) {
        glColor3f(0.16f, 0.16f, 0.16f);
        glPushMatrix();
        glTranslatef(pakhir_position, 0.0f, 0.0f);
        glBegin(GL_LINES);
            // 1st pakhi
            glVertex2f(-0.925f, 0.465f);  glVertex2f(-0.9f, 0.45f);
            glVertex2f(-0.9f, 0.45f);     glVertex2f(-0.875f, 0.465f);
            // 2nd pakhi
            glVertex2f(-0.865f, 0.515f);  glVertex2f(-0.84f, 0.5f);
            glVertex2f(-0.84f, 0.5f);     glVertex2f(-0.815f, 0.515f);
            // 3rd pakhi
            glVertex2f(-0.805f, 0.445f);  glVertex2f(-0.78f, 0.43f);
            glVertex2f(-0.78f, 0.43f);    glVertex2f(-0.755f, 0.445f);
            // 4th pakhi
            glVertex2f(-0.425f, 0.635f);  glVertex2f(-0.4f, 0.62f);
            glVertex2f(-0.4f, 0.62f);     glVertex2f(-0.375f, 0.635f);
            // 5th pakhi
            glVertex2f(-0.375f, 0.595f);  glVertex2f(-0.35f, 0.58f);
            glVertex2f(-0.35f, 0.58f);    glVertex2f(-0.325f, 0.595f);
        glEnd();
        glPopMatrix();

        // 2nd dol
        glPushMatrix();
        glTranslatef(pakhir_position - 2.0f, 0.0f, 0.0f);
        glBegin(GL_LINES);
            // 1st pakhi
            glVertex2f(-0.925f, 0.465f);  glVertex2f(-0.9f, 0.45f);
            glVertex2f(-0.9f, 0.45f);     glVertex2f(-0.875f, 0.465f);
            // 2nd pakhi
            glVertex2f(-0.865f, 0.515f);  glVertex2f(-0.84f, 0.5f);
            glVertex2f(-0.84f, 0.5f);     glVertex2f(-0.815f, 0.515f);
            // 3rd pakhi
            glVertex2f(-0.805f, 0.445f);  glVertex2f(-0.78f, 0.43f);
            glVertex2f(-0.78f, 0.43f);    glVertex2f(-0.755f, 0.445f);
            // 4th pakhi
            glVertex2f(-0.425f, 0.635f);  glVertex2f(-0.4f, 0.62f);
            glVertex2f(-0.4f, 0.62f);     glVertex2f(-0.375f, 0.635f);
            // 5th pakhi
            glVertex2f(-0.375f, 0.595f);  glVertex2f(-0.35f, 0.58f);
            glVertex2f(-0.35f, 0.58f);    glVertex2f(-0.325f, 0.595f);
        glEnd();
        glPopMatrix();
    }




    // ======================= Shohanul Islam Shapath =======================
    // ---------------- Sobuj math ----------------
    if (night == 0) glColor3f(0.42f, 0.75f, 0.29f);
    else            glColor3f(0.15f, 0.27f, 0.12f);
    glBegin(GL_QUADS);
        glVertex2f(-1.0f, -0.416f);
        glVertex2f(1.0f, -0.416f);
        glVertex2f(1.0f, -0.048f);
        glVertex2f(-1.0f, -0.048f);
    glEnd();

    // ---------------- Mather pichoner dike khet ----------------

    // 1st khet (holud sorisha)
    if (night == 0) glColor3f(0.94f, 0.8f, 0.16f);
    else            glColor3f(0.31f, 0.27f, 0.08f);
    glBegin(GL_QUADS);
    glVertex2f(-1.0f, -0.17f);
    glVertex2f(-0.62f, -0.17f);
    glVertex2f(-0.62f, -0.06f);
    glVertex2f(-1.0f, -0.06f);
    glEnd();
    // sari
    if (night == 0) glColor3f(0.75f, 0.64f, 0.13f);
    else            glColor3f(0.25f, 0.22f, 0.06f);
    glBegin(GL_LINES);
    glVertex2f(-1.0f, -0.155f);   glVertex2f(-0.62f, -0.155f);
    glVertex2f(-1.0f, -0.135f);   glVertex2f(-0.62f, -0.135f);
    glVertex2f(-1.0f, -0.115f);   glVertex2f(-0.62f, -0.115f);
    glVertex2f(-1.0f, -0.095f);   glVertex2f(-0.62f, -0.095f);
    glVertex2f(-1.0f, -0.075f);   glVertex2f(-0.62f, -0.075f);
    glEnd();

    // 2nd khet (sobuj dhan)
    if (night == 0) glColor3f(0.47f, 0.73f, 0.24f);
    else            glColor3f(0.14f, 0.24f, 0.1f);
    glBegin(GL_QUADS);
    glVertex2f(-0.6f, -0.15f);
    glVertex2f(-0.15f, -0.15f);
    glVertex2f(-0.15f, -0.06f);
    glVertex2f(-0.6f, -0.06f);
    glEnd();
    // sari
    if (night == 0) glColor3f(0.38f, 0.58f, 0.19f);
    else            glColor3f(0.11f, 0.19f, 0.08f);
    glBegin(GL_LINES);
    glVertex2f(-0.6f, -0.135f);   glVertex2f(-0.15f, -0.135f);
    glVertex2f(-0.6f, -0.115f);   glVertex2f(-0.15f, -0.115f);
    glVertex2f(-0.6f, -0.095f);   glVertex2f(-0.15f, -0.095f);
    glVertex2f(-0.6f, -0.075f);   glVertex2f(-0.15f, -0.075f);
    glEnd();

    // 3rd khet (holud sorisha)
    if (night == 0) glColor3f(0.94f, 0.8f, 0.16f);
    else            glColor3f(0.31f, 0.27f, 0.08f);
    glBegin(GL_QUADS);
    glVertex2f(0.15f, -0.2f);
    glVertex2f(0.45f, -0.2f);
    glVertex2f(0.45f, -0.07f);
    glVertex2f(0.15f, -0.07f);
    glEnd();
    // sari
    if (night == 0) glColor3f(0.75f, 0.64f, 0.13f);
    else            glColor3f(0.25f, 0.22f, 0.06f);
    glBegin(GL_LINES);
    glVertex2f(0.15f, -0.185f);   glVertex2f(0.45f, -0.185f);
    glVertex2f(0.15f, -0.165f);   glVertex2f(0.45f, -0.165f);
    glVertex2f(0.15f, -0.145f);   glVertex2f(0.45f, -0.145f);
    glVertex2f(0.15f, -0.125f);   glVertex2f(0.45f, -0.125f);
    glVertex2f(0.15f, -0.105f);   glVertex2f(0.45f, -0.105f);
    glVertex2f(0.15f, -0.085f);   glVertex2f(0.45f, -0.085f);
    glEnd();

    // 4th khet (sobuj dhan)
    if (night == 0) glColor3f(0.47f, 0.73f, 0.24f);
    else            glColor3f(0.14f, 0.24f, 0.1f);
    glBegin(GL_QUADS);
    glVertex2f(0.74f, -0.2f);
    glVertex2f(1.0f, -0.2f);
    glVertex2f(1.0f, -0.07f);
    glVertex2f(0.74f, -0.07f);
    glEnd();
    // sari
    if (night == 0) glColor3f(0.38f, 0.58f, 0.19f);
    else            glColor3f(0.11f, 0.19f, 0.08f);
    glBegin(GL_LINES);
    glVertex2f(0.74f, -0.185f);   glVertex2f(1.0f, -0.185f);
    glVertex2f(0.74f, -0.165f);   glVertex2f(1.0f, -0.165f);
    glVertex2f(0.74f, -0.145f);   glVertex2f(1.0f, -0.145f);
    glVertex2f(0.74f, -0.125f);   glVertex2f(1.0f, -0.125f);
    glVertex2f(0.74f, -0.105f);   glVertex2f(1.0f, -0.105f);
    glVertex2f(0.74f, -0.085f);   glVertex2f(1.0f, -0.085f);
    glEnd();

    // ---------------- Pichoner 6 ta gach ----------------
    // 1st gach
    if (night == 0) glColor3f(0.48f, 0.29f, 0.14f);
    else            glColor3f(0.29f, 0.18f, 0.09f);
    glBegin(GL_QUADS);
        glVertex2f(-0.9048f, -0.08f);
        glVertex2f(-0.8952f, -0.08f);
        glVertex2f(-0.8952f, -0.016f);
        glVertex2f(-0.9048f, -0.016f);
    glEnd();
    if (night == 0) glColor3f(0.18f, 0.55f, 0.23f);
    else            glColor3f(0.09f, 0.29f, 0.12f);
    glPushMatrix();
    glTranslatef(gacher_dol, 0.0f, 0.0f);
    glBegin(GL_POLYGON);
    for (int angle = 0; angle <= 360; angle++)
    {
        float rad = angle * 3.1416 / 180;
        float x = 0.0384f * cos(rad) * 0.625;
        float y = 0.0384f * sin(rad);
        glVertex2f(-0.9f + x, 0.0096f + y);
    }
    glEnd();
    glPopMatrix();

    // 2nd gach
    if (night == 0) glColor3f(0.48f, 0.29f, 0.14f);
    else            glColor3f(0.29f, 0.18f, 0.09f);
    glBegin(GL_QUADS);
        glVertex2f(-0.5295f, -0.08f);
        glVertex2f(-0.5205f, -0.08f);
        glVertex2f(-0.5205f, -0.02f);
        glVertex2f(-0.5295f, -0.02f);
    glEnd();
    if (night == 0) glColor3f(0.18f, 0.55f, 0.23f);
    else            glColor3f(0.09f, 0.29f, 0.12f);
    glPushMatrix();
    glTranslatef(gacher_dol, 0.0f, 0.0f);
    glBegin(GL_POLYGON);
    for (int angle = 0; angle <= 360; angle++)
    {
        float rad = angle * 3.1416 / 180;
        float x = 0.036f * cos(rad) * 0.625;
        float y = 0.036f * sin(rad);
        glVertex2f(-0.525f + x, 0.004f + y);
    }
    glEnd();
    glPopMatrix();

    // 3rd gach
    if (night == 0) glColor3f(0.48f, 0.29f, 0.14f);
    else            glColor3f(0.29f, 0.18f, 0.09f);
    glBegin(GL_QUADS);
        glVertex2f(-0.1039f, -0.08f);
        glVertex2f(-0.0961f, -0.08f);
        glVertex2f(-0.0961f, -0.028f);
        glVertex2f(-0.1039f, -0.028f);
    glEnd();
    if (night == 0) glColor3f(0.18f, 0.55f, 0.23f);
    else            glColor3f(0.09f, 0.29f, 0.12f);
    glPushMatrix();
    glTranslatef(gacher_dol, 0.0f, 0.0f);
    glBegin(GL_POLYGON);
    for (int angle = 0; angle <= 360; angle++)
    {
        float rad = angle * 3.1416 / 180;
        float x = 0.0312f * cos(rad) * 0.625;
        float y = 0.0312f * sin(rad);
        glVertex2f(-0.1f + x, -0.0072f + y);
    }
    glEnd();
    glPopMatrix();

    // 4th gach
    if (night == 0) glColor3f(0.48f, 0.29f, 0.14f);
    else            glColor3f(0.29f, 0.18f, 0.09f);
    glBegin(GL_QUADS);
        glVertex2f(0.1961f, -0.08f);
        glVertex2f(0.2039f, -0.08f);
        glVertex2f(0.2039f, -0.028f);
        glVertex2f(0.1961f, -0.028f);
    glEnd();
    if (night == 0) glColor3f(0.18f, 0.55f, 0.23f);
    else            glColor3f(0.09f, 0.29f, 0.12f);
    glPushMatrix();
    glTranslatef(gacher_dol, 0.0f, 0.0f);
    glBegin(GL_POLYGON);
    for (int angle = 0; angle <= 360; angle++)
    {
        float rad = angle * 3.1416 / 180;
        float x = 0.0312f * cos(rad) * 0.625;
        float y = 0.0312f * sin(rad);
        glVertex2f(0.2f + x, -0.0072f + y);
    }
    glEnd();
    glPopMatrix();

    // 5th gach
    if (night == 0) glColor3f(0.48f, 0.29f, 0.14f);
    else            glColor3f(0.29f, 0.18f, 0.09f);
    glBegin(GL_QUADS);
        glVertex2f(0.7452f, -0.08f);
        glVertex2f(0.7548f, -0.08f);
        glVertex2f(0.7548f, -0.016f);
        glVertex2f(0.7452f, -0.016f);
    glEnd();
    if (night == 0) glColor3f(0.18f, 0.55f, 0.23f);
    else            glColor3f(0.09f, 0.29f, 0.12f);
    glPushMatrix();
    glTranslatef(gacher_dol, 0.0f, 0.0f);
    glBegin(GL_POLYGON);
    for (int angle = 0; angle <= 360; angle++)
    {
        float rad = angle * 3.1416 / 180;
        float x = 0.0384f * cos(rad) * 0.625;
        float y = 0.0384f * sin(rad);
        glVertex2f(0.75f + x, 0.0096f + y);
    }
    glEnd();
    glPopMatrix();

    // 6th gach
    if (night == 0) glColor3f(0.48f, 0.29f, 0.14f);
    else            glColor3f(0.29f, 0.18f, 0.09f);
    glBegin(GL_QUADS);
        glVertex2f(0.9205f, -0.08f);
        glVertex2f(0.9295f, -0.08f);
        glVertex2f(0.9295f, -0.02f);
        glVertex2f(0.9205f, -0.02f);
    glEnd();
    if (night == 0) glColor3f(0.18f, 0.55f, 0.23f);
    else            glColor3f(0.09f, 0.29f, 0.12f);
    glPushMatrix();
    glTranslatef(gacher_dol, 0.0f, 0.0f);
    glBegin(GL_POLYGON);
    for (int angle = 0; angle <= 360; angle++)
    {
        float rad = angle * 3.1416 / 180;
        float x = 0.036f * cos(rad) * 0.625;
        float y = 0.036f * sin(rad);
        glVertex2f(0.925f + x, 0.004f + y);
    }
    glEnd();
    glPopMatrix();




    // ======================= Mahir Mohtab Ayman =======================
    // ---------------- Mati-r rasta ----------------
    if (night == 0) glColor3f(0.79f, 0.64f, 0.42f);
    else            glColor3f(0.35f, 0.29f, 0.2f);
    glBegin(GL_QUADS);
        glVertex2f(-0.118f, -0.408f);
        glVertex2f(0.143f, -0.408f);
        glVertex2f(0.1f, -0.36f);
        glVertex2f(-0.11f, -0.36f);
        glVertex2f(-0.11f, -0.36f);
        glVertex2f(0.1f, -0.36f);
        glVertex2f(0.077f, -0.312f);
        glVertex2f(-0.088f, -0.312f);
        glVertex2f(-0.088f, -0.312f);
        glVertex2f(0.077f, -0.312f);
        glVertex2f(0.073f, -0.264f);
        glVertex2f(-0.052f, -0.264f);
        glVertex2f(-0.052f, -0.264f);
        glVertex2f(0.073f, -0.264f);
        glVertex2f(0.08f, -0.22f);
        glVertex2f(-0.01f, -0.22f);
        glVertex2f(-0.01f, -0.22f);
        glVertex2f(0.08f, -0.22f);
        glVertex2f(0.095f, -0.18f);
        glVertex2f(0.035f, -0.18f);
        glVertex2f(0.035f, -0.18f);
        glVertex2f(0.095f, -0.18f);
        glVertex2f(0.115f, -0.144f);
        glVertex2f(0.075f, -0.144f);
        glVertex2f(0.075f, -0.144f);
        glVertex2f(0.115f, -0.144f);
        glVertex2f(0.13f, -0.112f);
        glVertex2f(0.11f, -0.112f);
    glEnd();

    // rastar dui pasher dag
    if (night == 0) glColor3f(0.66f, 0.52f, 0.31f);
    else            glColor3f(0.24f, 0.2f, 0.14f);
    glBegin(GL_LINES);
        glVertex2f(-0.118f, -0.408f);
        glVertex2f(-0.11f, -0.36f);
        glVertex2f(0.143f, -0.408f);
        glVertex2f(0.1f, -0.36f);
        glVertex2f(-0.11f, -0.36f);
        glVertex2f(-0.088f, -0.312f);
        glVertex2f(0.1f, -0.36f);
        glVertex2f(0.077f, -0.312f);
        glVertex2f(-0.088f, -0.312f);
        glVertex2f(-0.052f, -0.264f);
        glVertex2f(0.077f, -0.312f);
        glVertex2f(0.073f, -0.264f);
        glVertex2f(-0.052f, -0.264f);
        glVertex2f(-0.01f, -0.22f);
        glVertex2f(0.073f, -0.264f);
        glVertex2f(0.08f, -0.22f);
        glVertex2f(-0.01f, -0.22f);
        glVertex2f(0.035f, -0.18f);
        glVertex2f(0.08f, -0.22f);
        glVertex2f(0.095f, -0.18f);
        glVertex2f(0.035f, -0.18f);
        glVertex2f(0.075f, -0.144f);
        glVertex2f(0.095f, -0.18f);
        glVertex2f(0.115f, -0.144f);
        glVertex2f(0.075f, -0.144f);
        glVertex2f(0.11f, -0.112f);
        glVertex2f(0.115f, -0.144f);
        glVertex2f(0.13f, -0.112f);
    glEnd();




    // ======================= Shohanul Islam Shapath =======================
    // ---------------- Nagor dola ----------------
    glColor3f(0.33f, 0.33f, 0.33f);
    glBegin(GL_QUADS);
        glVertex2f(0.246f, 0.152f);
        glVertex2f(0.254f, 0.152f);
        glVertex2f(0.199f, -0.104f);
        glVertex2f(0.191f, -0.104f);
        glVertex2f(0.246f, 0.152f);
        glVertex2f(0.254f, 0.152f);
        glVertex2f(0.309f, -0.104f);
        glVertex2f(0.301f, -0.104f);
        glVertex2f(0.183f, -0.098f);
        glVertex2f(0.317f, -0.098f);
        glVertex2f(0.317f, -0.11f);
        glVertex2f(0.183f, -0.11f);
    glEnd();

    // chaka
    if (night == 0) glColor3f(0.75f, 0.22f, 0.17f);
    else            glColor3f(0.43f, 0.14f, 0.11f);
    glBegin(GL_LINES);
    for (int j = 0; j < 360; j += 15) {
        float a1 = (j + wheelAngle) * 3.1416f / 180.0f;
        float a2 = (j + 15 + wheelAngle) * 3.1416f / 180.0f;
        glVertex2f(0.25f + 0.136f * 0.625f * cos(a1), 0.152f + 0.136f * sin(a1));
        glVertex2f(0.25f + 0.136f * 0.625f * cos(a2), 0.152f + 0.136f * sin(a2));
    }
    for (int j = 0; j < 360; j += 45) {
        float a = (j + wheelAngle) * 3.1416f / 180.0f;
        glVertex2f(0.25f, 0.152f);
        glVertex2f(0.25f + 0.136f * 0.625f * cos(a), 0.152f + 0.136f * sin(a));
    }
    glEnd();

    glColor3f(0.2f, 0.2f, 0.2f);
    glBegin(GL_POLYGON);
    for (int angle = 0; angle <= 360; angle++)
    {
        float rad = angle * 3.1416 / 180;
        float x = 0.012f * cos(rad) * 0.625;
        float y = 0.012f * sin(rad);
        glVertex2f(0.25f + x, 0.152f + y);
    }
    glEnd();

    // ---------------- Barir pichone 2 ta gach ----------------
    // 1st gach
    if (night == 0) glColor3f(0.48f, 0.29f, 0.14f);
    else            glColor3f(0.29f, 0.18f, 0.09f);
    glBegin(GL_QUADS);
        glVertex2f(-0.7584f, -0.192f);
        glVertex2f(-0.7416f, -0.192f);
        glVertex2f(-0.7416f, -0.08f);
        glVertex2f(-0.7584f, -0.08f);
    glEnd();
    if (night == 0) glColor3f(0.18f, 0.55f, 0.23f);
    else            glColor3f(0.09f, 0.29f, 0.12f);
    glPushMatrix();
    glTranslatef(gacher_dol, 0.0f, 0.0f);
    glBegin(GL_POLYGON);
    for (int angle = 0; angle <= 360; angle++)
    {
        float rad = angle * 3.1416 / 180;
        float x = 0.0672f * cos(rad) * 0.625;
        float y = 0.0672f * sin(rad);
        glVertex2f(-0.75f + x, -0.0352f + y);
    }
    glEnd();
    glPopMatrix();

    // 2nd gach
    if (night == 0) glColor3f(0.48f, 0.29f, 0.14f);
    else            glColor3f(0.29f, 0.18f, 0.09f);
    glBegin(GL_QUADS);
        glVertex2f(-0.181f, -0.152f);
        glVertex2f(-0.169f, -0.152f);
        glVertex2f(-0.169f, -0.072f);
        glVertex2f(-0.181f, -0.072f);
    glEnd();
    if (night == 0) glColor3f(0.18f, 0.55f, 0.23f);
    else            glColor3f(0.09f, 0.29f, 0.12f);
    glPushMatrix();
    glTranslatef(gacher_dol, 0.0f, 0.0f);
    glBegin(GL_POLYGON);
    for (int angle = 0; angle <= 360; angle++)
    {
        float rad = angle * 3.1416 / 180;
        float x = 0.048f * cos(rad) * 0.625;
        float y = 0.048f * sin(rad);
        glVertex2f(-0.175f + x, -0.04f + y);
    }
    glEnd();
    glPopMatrix();

    // ---------------- 3 ta tal gach ----------------
    // 1st tal gach
    // guri
    if (night == 0) glColor3f(0.55f, 0.39f, 0.24f);
    else            glColor3f(0.27f, 0.2f, 0.12f);
    glBegin(GL_QUADS);
        glVertex2f(-0.978f, -0.24f);
        glVertex2f(-0.962f, -0.24f);
        glVertex2f(-0.945f, 0.18f);
        glVertex2f(-0.955f, 0.18f);
    glEnd();
    // pata ar narkel
    glPushMatrix();
    glTranslatef(gacher_dol, 0.0f, 0.0f);
    if (night == 0) glColor3f(0.13f, 0.47f, 0.2f);
    else            glColor3f(0.06f, 0.22f, 0.1f);
    glBegin(GL_TRIANGLES);
        glVertex2f(-0.95f, 0.19f); glVertex2f(-0.95f, 0.17f); glVertex2f(-1.02f, 0.12f);
        glVertex2f(-0.95f, 0.19f); glVertex2f(-0.95f, 0.17f); glVertex2f(-1.01f, 0.21f);
        glVertex2f(-0.95f, 0.19f); glVertex2f(-0.95f, 0.17f); glVertex2f(-0.965f, 0.25f);
        glVertex2f(-0.95f, 0.19f); glVertex2f(-0.95f, 0.17f); glVertex2f(-0.925f, 0.25f);
        glVertex2f(-0.95f, 0.19f); glVertex2f(-0.95f, 0.17f); glVertex2f(-0.885f, 0.21f);
        glVertex2f(-0.95f, 0.19f); glVertex2f(-0.95f, 0.17f); glVertex2f(-0.88f, 0.12f);
    glEnd();
    if (night == 0) glColor3f(0.43f, 0.29f, 0.14f);
    else            glColor3f(0.22f, 0.15f, 0.07f);
    glBegin(GL_POLYGON);
    for (int angle = 0; angle <= 360; angle++)
    {
        float rad = angle * 3.1416 / 180;
        float x = 0.012f * cos(rad) * 0.625;
        float y = 0.012f * sin(rad);
        glVertex2f(-0.958f + x, 0.165f + y);
    }
    glEnd();
    glBegin(GL_POLYGON);
    for (int angle = 0; angle <= 360; angle++)
    {
        float rad = angle * 3.1416 / 180;
        float x = 0.012f * cos(rad) * 0.625;
        float y = 0.012f * sin(rad);
        glVertex2f(-0.942f + x, 0.165f + y);
    }
    glEnd();
    glBegin(GL_POLYGON);
    for (int angle = 0; angle <= 360; angle++)
    {
        float rad = angle * 3.1416 / 180;
        float x = 0.012f * cos(rad) * 0.625;
        float y = 0.012f * sin(rad);
        glVertex2f(-0.95f + x, 0.152f + y);
    }
    glEnd();
    glPopMatrix();

    // 2nd tal gach
    // guri
    if (night == 0) glColor3f(0.55f, 0.39f, 0.24f);
    else            glColor3f(0.27f, 0.2f, 0.12f);
    glBegin(GL_QUADS);
        glVertex2f(-0.138f, -0.16f);
        glVertex2f(-0.122f, -0.16f);
        glVertex2f(-0.105f, 0.2f);
        glVertex2f(-0.115f, 0.2f);
    glEnd();
    // pata ar narkel
    glPushMatrix();
    glTranslatef(gacher_dol, 0.0f, 0.0f);
    if (night == 0) glColor3f(0.13f, 0.47f, 0.2f);
    else            glColor3f(0.06f, 0.22f, 0.1f);
    glBegin(GL_TRIANGLES);
        glVertex2f(-0.11f, 0.21f); glVertex2f(-0.11f, 0.19f); glVertex2f(-0.18f, 0.14f);
        glVertex2f(-0.11f, 0.21f); glVertex2f(-0.11f, 0.19f); glVertex2f(-0.17f, 0.23f);
        glVertex2f(-0.11f, 0.21f); glVertex2f(-0.11f, 0.19f); glVertex2f(-0.125f, 0.27f);
        glVertex2f(-0.11f, 0.21f); glVertex2f(-0.11f, 0.19f); glVertex2f(-0.085f, 0.27f);
        glVertex2f(-0.11f, 0.21f); glVertex2f(-0.11f, 0.19f); glVertex2f(-0.045f, 0.23f);
        glVertex2f(-0.11f, 0.21f); glVertex2f(-0.11f, 0.19f); glVertex2f(-0.04f, 0.14f);
    glEnd();
    if (night == 0) glColor3f(0.43f, 0.29f, 0.14f);
    else            glColor3f(0.22f, 0.15f, 0.07f);
    glBegin(GL_POLYGON);
    for (int angle = 0; angle <= 360; angle++)
    {
        float rad = angle * 3.1416 / 180;
        float x = 0.012f * cos(rad) * 0.625;
        float y = 0.012f * sin(rad);
        glVertex2f(-0.118f + x, 0.185f + y);
    }
    glEnd();
    glBegin(GL_POLYGON);
    for (int angle = 0; angle <= 360; angle++)
    {
        float rad = angle * 3.1416 / 180;
        float x = 0.012f * cos(rad) * 0.625;
        float y = 0.012f * sin(rad);
        glVertex2f(-0.102f + x, 0.185f + y);
    }
    glEnd();
    glBegin(GL_POLYGON);
    for (int angle = 0; angle <= 360; angle++)
    {
        float rad = angle * 3.1416 / 180;
        float x = 0.012f * cos(rad) * 0.625;
        float y = 0.012f * sin(rad);
        glVertex2f(-0.11f + x, 0.172f + y);
    }
    glEnd();
    glPopMatrix();

    // 3rd tal gach
    // guri
    if (night == 0) glColor3f(0.55f, 0.39f, 0.24f);
    else            glColor3f(0.27f, 0.2f, 0.12f);
    glBegin(GL_QUADS);
        glVertex2f(0.822f, -0.14f);
        glVertex2f(0.838f, -0.14f);
        glVertex2f(0.855f, 0.2f);
        glVertex2f(0.845f, 0.2f);
    glEnd();
    // pata ar narkel
    glPushMatrix();
    glTranslatef(gacher_dol, 0.0f, 0.0f);
    if (night == 0) glColor3f(0.13f, 0.47f, 0.2f);
    else            glColor3f(0.06f, 0.22f, 0.1f);
    glBegin(GL_TRIANGLES);
        glVertex2f(0.85f, 0.21f); glVertex2f(0.85f, 0.19f); glVertex2f(0.78f, 0.14f);
        glVertex2f(0.85f, 0.21f); glVertex2f(0.85f, 0.19f); glVertex2f(0.79f, 0.23f);
        glVertex2f(0.85f, 0.21f); glVertex2f(0.85f, 0.19f); glVertex2f(0.835f, 0.27f);
        glVertex2f(0.85f, 0.21f); glVertex2f(0.85f, 0.19f); glVertex2f(0.875f, 0.27f);
        glVertex2f(0.85f, 0.21f); glVertex2f(0.85f, 0.19f); glVertex2f(0.915f, 0.23f);
        glVertex2f(0.85f, 0.21f); glVertex2f(0.85f, 0.19f); glVertex2f(0.92f, 0.14f);
    glEnd();
    if (night == 0) glColor3f(0.43f, 0.29f, 0.14f);
    else            glColor3f(0.22f, 0.15f, 0.07f);
    glBegin(GL_POLYGON);
    for (int angle = 0; angle <= 360; angle++)
    {
        float rad = angle * 3.1416 / 180;
        float x = 0.012f * cos(rad) * 0.625;
        float y = 0.012f * sin(rad);
        glVertex2f(0.842f + x, 0.185f + y);
    }
    glEnd();
    glBegin(GL_POLYGON);
    for (int angle = 0; angle <= 360; angle++)
    {
        float rad = angle * 3.1416 / 180;
        float x = 0.012f * cos(rad) * 0.625;
        float y = 0.012f * sin(rad);
        glVertex2f(0.858f + x, 0.185f + y);
    }
    glEnd();
    glBegin(GL_POLYGON);
    for (int angle = 0; angle <= 360; angle++)
    {
        float rad = angle * 3.1416 / 180;
        float x = 0.012f * cos(rad) * 0.625;
        float y = 0.012f * sin(rad);
        glVertex2f(0.85f + x, 0.172f + y);
    }
    glEnd();
    glPopMatrix();




    // ======================= Mahir Mohtab Ayman =======================
    // ---------------- Durer chhoto ghor ----------------
    if (night == 0) glColor3f(0.91f, 0.78f, 0.61f);
    else            glColor3f(0.63f, 0.54f, 0.42f);
    glBegin(GL_QUADS);
        glVertex2f(-0.325f, -0.184f);
        glVertex2f(-0.205f, -0.184f);
        glVertex2f(-0.205f, -0.08f);
        glVertex2f(-0.325f, -0.08f);
    glEnd();
    // chal
    if (night == 0) glColor3f(0.18f, 0.44f, 0.56f);
    else            glColor3f(0.09f, 0.22f, 0.28f);
    glBegin(GL_TRIANGLES);
        glVertex2f(-0.337f, -0.088f);
        glVertex2f(-0.193f, -0.088f);
        glVertex2f(-0.265f, 0.001f);
    glEnd();
    // dorja
    if (night == 0) glColor3f(0.42f, 0.24f, 0.12f);
    else            glColor3f(0.24f, 0.14f, 0.07f);
    glBegin(GL_QUADS);
        glVertex2f(-0.277f, -0.184f);
        glVertex2f(-0.253f, -0.184f);
        glVertex2f(-0.253f, -0.122f);
        glVertex2f(-0.277f, -0.122f);
    glEnd();
    // 2 ta janala
    if (night == 0) glColor3f(0.36f, 0.68f, 0.89f);
    else {
        glEnable(GL_LIGHTING);
        // janala r alo
        GLfloat deyaler_alo[] = {5.0f * (160 + (255 - 160) * 0.5f * bati) / 255.0f,
                                 5.0f * (138 + (216 - 138) * 0.5f * bati) / 255.0f,
                                 5.0f * (108 + (107 - 108) * 0.5f * bati) / 255.0f, 1.0f};
        glLightModelfv(GL_LIGHT_MODEL_AMBIENT, deyaler_alo);
        glBegin(GL_QUADS);
            glVertex2f(-0.321f, -0.147f);  glVertex2f(-0.283f, -0.147f);  glVertex2f(-0.283f, -0.096f);  glVertex2f(-0.321f, -0.096f);
            glVertex2f(-0.247f, -0.147f);  glVertex2f(-0.209f, -0.147f);  glVertex2f(-0.209f, -0.096f);  glVertex2f(-0.247f, -0.096f);
        glEnd();
        GLfloat janalar_alo[] = {5.0f * bati, 5.0f * 0.85f * bati, 5.0f * 0.42f * bati, 1.0f};
        glLightModelfv(GL_LIGHT_MODEL_AMBIENT, janalar_alo);
    }
    glBegin(GL_QUADS);
        glVertex2f(-0.313f, -0.137f);
        glVertex2f(-0.291f, -0.137f);
        glVertex2f(-0.291f, -0.106f);
        glVertex2f(-0.313f, -0.106f);
        glVertex2f(-0.239f, -0.137f);
        glVertex2f(-0.217f, -0.137f);
        glVertex2f(-0.217f, -0.106f);
        glVertex2f(-0.239f, -0.106f);
    glEnd();
    glDisable(GL_LIGHTING);

    // ---------------- Kachher boro ghor ----------------
    if (night == 0) glColor3f(0.95f, 0.84f, 0.66f);
    else            glColor3f(0.66f, 0.58f, 0.45f);
    glBegin(GL_QUADS);
        glVertex2f(-0.7f, -0.352f);
        glVertex2f(-0.44f, -0.352f);
        glVertex2f(-0.44f, -0.12f);
        glVertex2f(-0.7f, -0.12f);
    glEnd();
    // chal
    if (night == 0) glColor3f(0.75f, 0.22f, 0.17f);
    else            glColor3f(0.43f, 0.14f, 0.11f);
    glBegin(GL_TRIANGLES);
        glVertex2f(-0.726f, -0.128f);
        glVertex2f(-0.414f, -0.128f);
        glVertex2f(-0.57f, 0.055f);
    glEnd();
    // dorja
    if (night == 0) glColor3f(0.42f, 0.24f, 0.12f);
    else            glColor3f(0.24f, 0.14f, 0.07f);
    glBegin(GL_QUADS);
        glVertex2f(-0.596f, -0.352f);
        glVertex2f(-0.544f, -0.352f);
        glVertex2f(-0.544f, -0.213f);
        glVertex2f(-0.596f, -0.213f);
    glEnd();
    // 2 ta janala
    if (night == 0) glColor3f(0.36f, 0.68f, 0.89f);
    else {
        glEnable(GL_LIGHTING);
        // janala r alo
        GLfloat deyaler_alo[] = {5.0f * (168 + (255 - 168) * 0.5f * bati) / 255.0f,
                                 5.0f * (148 + (216 - 148) * 0.5f * bati) / 255.0f,
                                 5.0f * (116 + (107 - 116) * 0.5f * bati) / 255.0f, 1.0f};
        glLightModelfv(GL_LIGHT_MODEL_AMBIENT, deyaler_alo);
        glBegin(GL_QUADS);
            glVertex2f(-0.686f, -0.264f);  glVertex2f(-0.615f, -0.264f);  glVertex2f(-0.615f, -0.162f);  glVertex2f(-0.686f, -0.162f);
            glVertex2f(-0.525f, -0.264f);  glVertex2f(-0.454f, -0.264f);  glVertex2f(-0.454f, -0.162f);  glVertex2f(-0.525f, -0.162f);
        glEnd();
        GLfloat janalar_alo[] = {5.0f * bati, 5.0f * 0.85f * bati, 5.0f * 0.42f * bati, 1.0f};
        glLightModelfv(GL_LIGHT_MODEL_AMBIENT, janalar_alo);
    }
    glBegin(GL_QUADS);
        glVertex2f(-0.674f, -0.248f);
        glVertex2f(-0.627f, -0.248f);
        glVertex2f(-0.627f, -0.178f);
        glVertex2f(-0.674f, -0.178f);
        glVertex2f(-0.513f, -0.248f);
        glVertex2f(-0.466f, -0.248f);
        glVertex2f(-0.466f, -0.178f);
        glVertex2f(-0.513f, -0.178f);
    glEnd();
    glDisable(GL_LIGHTING);




    // ======================= Shohanul Islam Shapath =======================
    // ---------------- Boro ghorer shamne bash er bera ----------------
    if (night == 0) glColor3f(0.67f, 0.49f, 0.27f);
    else            glColor3f(0.29f, 0.22f, 0.13f);
    glBegin(GL_LINES);
        // 2 ta shoja bash
        glVertex2f(-0.74f, -0.37f);  glVertex2f(-0.61f, -0.37f);
        glVertex2f(-0.74f, -0.34f);  glVertex2f(-0.61f, -0.34f);
        glVertex2f(-0.53f, -0.37f);  glVertex2f(-0.4f, -0.37f);
        glVertex2f(-0.53f, -0.34f);  glVertex2f(-0.4f, -0.34f);
        // khuti
        glVertex2f(-0.74f, -0.385f); glVertex2f(-0.74f, -0.325f);
        glVertex2f(-0.71f, -0.385f); glVertex2f(-0.71f, -0.325f);
        glVertex2f(-0.68f, -0.385f); glVertex2f(-0.68f, -0.325f);
        glVertex2f(-0.65f, -0.385f); glVertex2f(-0.65f, -0.325f);
        glVertex2f(-0.62f, -0.385f); glVertex2f(-0.62f, -0.325f);
        glVertex2f(-0.52f, -0.385f); glVertex2f(-0.52f, -0.325f);
        glVertex2f(-0.49f, -0.385f); glVertex2f(-0.49f, -0.325f);
        glVertex2f(-0.46f, -0.385f); glVertex2f(-0.46f, -0.325f);
        glVertex2f(-0.43f, -0.385f); glVertex2f(-0.43f, -0.325f);
        glVertex2f(-0.4f, -0.385f);  glVertex2f(-0.4f, -0.325f);
    glEnd();

    // ---------------- Barir shamne 1 ta boro gach ----------------
    // boro gach
    if (night == 0) glColor3f(0.48f, 0.29f, 0.14f);
    else            glColor3f(0.29f, 0.18f, 0.09f);
    glBegin(GL_QUADS);
        glVertex2f(-0.8585f, -0.4f);
        glVertex2f(-0.8315f, -0.4f);
        glVertex2f(-0.8315f, -0.22f);
        glVertex2f(-0.8585f, -0.22f);
    glEnd();
    if (night == 0) glColor3f(0.18f, 0.55f, 0.23f);
    else            glColor3f(0.09f, 0.29f, 0.12f);
    glPushMatrix();
    glTranslatef(gacher_dol, 0.0f, 0.0f);
    glBegin(GL_POLYGON);
    for (int angle = 0; angle <= 360; angle++)
    {
        float rad = angle * 3.1416 / 180;
        float x = 0.108f * cos(rad) * 0.625;
        float y = 0.108f * sin(rad);
        glVertex2f(-0.845f + x, -0.148f + y);
    }
    glEnd();
    glPopMatrix();

    // ---------------- Rastar dan pasher gach ----------------
    // 1st gach
    if (night == 0) glColor3f(0.48f, 0.29f, 0.14f);
    else            glColor3f(0.29f, 0.18f, 0.09f);
    glBegin(GL_QUADS);
        glVertex2f(0.3655f, -0.2f);
        glVertex2f(0.3745f, -0.2f);
        glVertex2f(0.3745f, -0.14f);
        glVertex2f(0.3655f, -0.14f);
    glEnd();
    if (night == 0) glColor3f(0.18f, 0.55f, 0.23f);
    else            glColor3f(0.09f, 0.29f, 0.12f);
    glPushMatrix();
    glTranslatef(gacher_dol, 0.0f, 0.0f);
    glBegin(GL_POLYGON);
    for (int angle = 0; angle <= 360; angle++)
    {
        float rad = angle * 3.1416 / 180;
        float x = 0.036f * cos(rad) * 0.625;
        float y = 0.036f * sin(rad);
        glVertex2f(0.37f + x, -0.116f + y);
    }
    glEnd();
    glPopMatrix();

    // 2nd gach
    if (night == 0) glColor3f(0.48f, 0.29f, 0.14f);
    else            glColor3f(0.29f, 0.18f, 0.09f);
    glBegin(GL_QUADS);
        glVertex2f(0.9175f, -0.384f);
        glVertex2f(0.9325f, -0.384f);
        glVertex2f(0.9325f, -0.284f);
        glVertex2f(0.9175f, -0.284f);
    glEnd();
    if (night == 0) glColor3f(0.18f, 0.55f, 0.23f);
    else            glColor3f(0.09f, 0.29f, 0.12f);
    glPushMatrix();
    glTranslatef(gacher_dol, 0.0f, 0.0f);
    glBegin(GL_POLYGON);
    for (int angle = 0; angle <= 360; angle++)
    {
        float rad = angle * 3.1416 / 180;
        float x = 0.06f * cos(rad) * 0.625;
        float y = 0.06f * sin(rad);
        glVertex2f(0.925f + x, -0.244f + y);
    }
    glEnd();
    glPopMatrix();

    // ---------------- Rasta ar dokan er majhe 2 ta khor er gada ----------------

    // 1st gada
    // majher khuti
    if (night == 0) glColor3f(0.43f, 0.29f, 0.14f);
    else            glColor3f(0.22f, 0.15f, 0.07f);
    glBegin(GL_LINES);
    glVertex2f(0.25f, -0.36f);
    glVertex2f(0.25f, -0.24f);
    glEnd();
    // khor
    if (night == 0) glColor3f(0.87f, 0.7f, 0.24f);
    else            glColor3f(0.39f, 0.32f, 0.14f);
    glBegin(GL_POLYGON);
    for (int angle = 0; angle <= 180; angle++)
    {
        float rad = angle * 3.1416 / 180;
        float x = 0.075f * cos(rad) * 0.625;
        float y = 0.09f * sin(rad);
        glVertex2f(0.25f + x, -0.36f + y);
    }
    glEnd();
    // upore chhoto chura
    glBegin(GL_TRIANGLES);
    glVertex2f(0.228f, -0.277f);
    glVertex2f(0.273f, -0.277f);
    glVertex2f(0.25f, -0.251f);
    glEnd();
    // khor er gaye 2 ta dag
    if (night == 0) glColor3f(0.75f, 0.57f, 0.16f);
    else            glColor3f(0.31f, 0.25f, 0.11f);
    glBegin(GL_LINES);
    glVertex2f(0.209f, -0.33f); glVertex2f(0.291f, -0.33f);
    glVertex2f(0.216f, -0.3f);  glVertex2f(0.284f, -0.3f);
    glEnd();

    // 2nd gada
    // majher khuti
    if (night == 0) glColor3f(0.43f, 0.29f, 0.14f);
    else            glColor3f(0.22f, 0.15f, 0.07f);
    glBegin(GL_LINES);
    glVertex2f(0.36f, -0.33f);
    glVertex2f(0.36f, -0.242f);
    glEnd();
    // khor
    if (night == 0) glColor3f(0.87f, 0.7f, 0.24f);
    else            glColor3f(0.39f, 0.32f, 0.14f);
    glBegin(GL_POLYGON);
    for (int angle = 0; angle <= 180; angle++)
    {
        float rad = angle * 3.1416 / 180;
        float x = 0.055f * cos(rad) * 0.625;
        float y = 0.066f * sin(rad);
        glVertex2f(0.36f + x, -0.33f + y);
    }
    glEnd();
    // upore chhoto chura
    glBegin(GL_TRIANGLES);
    glVertex2f(0.343f, -0.27f);
    glVertex2f(0.377f, -0.27f);
    glVertex2f(0.36f, -0.25f);
    glEnd();
    // khor er gaye 2 ta dag
    if (night == 0) glColor3f(0.75f, 0.57f, 0.16f);
    else            glColor3f(0.31f, 0.25f, 0.11f);
    glBegin(GL_LINES);
    glVertex2f(0.33f, -0.308f); glVertex2f(0.39f, -0.308f);
    glVertex2f(0.335f, -0.286f); glVertex2f(0.385f, -0.286f);
    glEnd();

    // ---------------- Jhop ----------------
    if (night == 0) glColor3f(0.16f, 0.51f, 0.2f);
    else            glColor3f(0.07f, 0.24f, 0.09f);

    // 1st jhop (3 ta circle)
    glBegin(GL_POLYGON);
    for (int angle = 0; angle <= 360; angle++)
    {
        float rad = angle * 3.1416 / 180;
        float x = 0.03f * cos(rad) * 0.625;
        float y = 0.03f * sin(rad);
        glVertex2f(-0.445f + x, -0.37f + y);
    }
    glEnd();
    glBegin(GL_POLYGON);
    for (int angle = 0; angle <= 360; angle++)
    {
        float rad = angle * 3.1416 / 180;
        float x = 0.03f * cos(rad) * 0.625;
        float y = 0.03f * sin(rad);
        glVertex2f(-0.395f + x, -0.37f + y);
    }
    glEnd();
    glBegin(GL_POLYGON);
    for (int angle = 0; angle <= 360; angle++)
    {
        float rad = angle * 3.1416 / 180;
        float x = 0.035f * cos(rad) * 0.625;
        float y = 0.035f * sin(rad);
        glVertex2f(-0.42f + x, -0.35f + y);
    }
    glEnd();

    // 2nd jhop (3 ta circle)
    glBegin(GL_POLYGON);
    for (int angle = 0; angle <= 360; angle++)
    {
        float rad = angle * 3.1416 / 180;
        float x = 0.03f * cos(rad) * 0.625;
        float y = 0.03f * sin(rad);
        glVertex2f(-0.225f + x, -0.38f + y);
    }
    glEnd();
    glBegin(GL_POLYGON);
    for (int angle = 0; angle <= 360; angle++)
    {
        float rad = angle * 3.1416 / 180;
        float x = 0.03f * cos(rad) * 0.625;
        float y = 0.03f * sin(rad);
        glVertex2f(-0.175f + x, -0.38f + y);
    }
    glEnd();
    glBegin(GL_POLYGON);
    for (int angle = 0; angle <= 360; angle++)
    {
        float rad = angle * 3.1416 / 180;
        float x = 0.035f * cos(rad) * 0.625;
        float y = 0.035f * sin(rad);
        glVertex2f(-0.2f + x, -0.36f + y);
    }
    glEnd();

    // 3rd jhop (3 ta circle)
    glBegin(GL_POLYGON);
    for (int angle = 0; angle <= 360; angle++)
    {
        float rad = angle * 3.1416 / 180;
        float x = 0.03f * cos(rad) * 0.625;
        float y = 0.03f * sin(rad);
        glVertex2f(0.145f + x, -0.39f + y);
    }
    glEnd();
    glBegin(GL_POLYGON);
    for (int angle = 0; angle <= 360; angle++)
    {
        float rad = angle * 3.1416 / 180;
        float x = 0.03f * cos(rad) * 0.625;
        float y = 0.03f * sin(rad);
        glVertex2f(0.195f + x, -0.39f + y);
    }
    glEnd();
    glBegin(GL_POLYGON);
    for (int angle = 0; angle <= 360; angle++)
    {
        float rad = angle * 3.1416 / 180;
        float x = 0.035f * cos(rad) * 0.625;
        float y = 0.035f * sin(rad);
        glVertex2f(0.17f + x, -0.37f + y);
    }
    glEnd();

    // 4th jhop (3 ta circle)
    glBegin(GL_POLYGON);
    for (int angle = 0; angle <= 360; angle++)
    {
        float rad = angle * 3.1416 / 180;
        float x = 0.03f * cos(rad) * 0.625;
        float y = 0.03f * sin(rad);
        glVertex2f(-1.005f + x, -0.39f + y);
    }
    glEnd();
    glBegin(GL_POLYGON);
    for (int angle = 0; angle <= 360; angle++)
    {
        float rad = angle * 3.1416 / 180;
        float x = 0.03f * cos(rad) * 0.625;
        float y = 0.03f * sin(rad);
        glVertex2f(-0.955f + x, -0.39f + y);
    }
    glEnd();
    glBegin(GL_POLYGON);
    for (int angle = 0; angle <= 360; angle++)
    {
        float rad = angle * 3.1416 / 180;
        float x = 0.035f * cos(rad) * 0.625;
        float y = 0.035f * sin(rad);
        glVertex2f(-0.98f + x, -0.37f + y);
    }
    glEnd();

    // ---------------- Biddut er ghurnon ----------------
    if (night == 0) glColor3f(0.91f, 0.91f, 0.91f);
    else            glColor3f(0.54f, 0.56f, 0.59f);
    glBegin(GL_POLYGON);
        glVertex2f(-0.385f, -0.36f);
        glVertex2f(-0.365f, -0.36f);
        glVertex2f(-0.371f, 0.024f);
        glVertex2f(-0.379f, 0.024f);
    glEnd();
    // 3 ta pakha
    if (night == 0) glColor3f(0.96f, 0.96f, 0.96f);
    else            glColor3f(0.54f, 0.56f, 0.59f);
    glBegin(GL_TRIANGLES);
    for (int j = 0; j < 360; j += 120) {
        float a = (j + fanAngle) * 3.1416f / 180.0f;
        float side = (j + fanAngle + 90) * 3.1416f / 180.0f;
        glVertex2f(-0.375f + 0.012f * 0.625f * cos(side), 0.024f + 0.012f * sin(side));
        glVertex2f(-0.375f - 0.012f * 0.625f * cos(side), 0.024f - 0.012f * sin(side));
        glVertex2f(-0.375f + 0.152f * 0.625f * cos(a), 0.024f + 0.152f * sin(a));
    }
    glEnd();

    glColor3f(0.6f, 0.6f, 0.6f);
    glBegin(GL_POLYGON);
    for (int angle = 0; angle <= 360; angle++)
    {
        float rad = angle * 3.1416 / 180;
        float x = 0.016f * cos(rad) * 0.625;
        float y = 0.016f * sin(rad);
        glVertex2f(-0.375f + x, 0.024f + y);
    }
    glEnd();




    // ======================= Yasir Zaman Tasfin =======================
    // ---------------- Dokan ----------------
    if (night == 0) glColor3f(0.91f, 0.84f, 0.69f);
    else            glColor3f(0.43f, 0.38f, 0.31f);
    glBegin(GL_QUADS);
        glVertex2f(0.438f, -0.32f);
        glVertex2f(0.762f, -0.32f);
        glVertex2f(0.762f, -0.088f);
        glVertex2f(0.438f, -0.088f);
    glEnd();
    // chal
    if (night == 0) glColor3f(0.56f, 0.35f, 0.17f);
    else            glColor3f(0.24f, 0.15f, 0.09f);
    glBegin(GL_TRIANGLES);
        glVertex2f(0.413f, -0.096f);
        glVertex2f(0.788f, -0.096f);
        glVertex2f(0.6f, 0.024f);
    glEnd();

    if (night == 0 && rain == 0 && bhor == 0) {
        // dokan khola
        glColor3f(0.35f, 0.24f, 0.15f);
        glBegin(GL_QUADS);
            glVertex2f(0.462f, -0.248f);
            glVertex2f(0.738f, -0.248f);
            glVertex2f(0.738f, -0.128f);
            glVertex2f(0.462f, -0.128f);
        glEnd();

        // tak
        glColor3f(0.54f, 0.42f, 0.29f);
        glBegin(GL_LINES);
            glVertex2f(0.462f, -0.188f);
            glVertex2f(0.738f, -0.188f);
        glEnd();

        // uporer tak er jinish
        glBegin(GL_QUADS);
        glColor3f(0.9f, 0.15f, 0.12f);
        glVertex2f(0.475f, -0.18f);
        glVertex2f(0.498f, -0.18f);
        glVertex2f(0.498f, -0.14f);
        glVertex2f(0.475f, -0.14f);
        glColor3f(1.0f, 0.71f, 0.0f);
        glVertex2f(0.508f, -0.18f);
        glVertex2f(0.53f, -0.18f);
        glVertex2f(0.53f, -0.14f);
        glVertex2f(0.508f, -0.14f);
        glColor3f(0.0f, 0.63f, 0.35f);
        glVertex2f(0.54f, -0.18f);
        glVertex2f(0.562f, -0.18f);
        glVertex2f(0.562f, -0.14f);
        glVertex2f(0.54f, -0.14f);
        glColor3f(0.04f, 0.36f, 1.0f);
        glVertex2f(0.573f, -0.18f);
        glVertex2f(0.595f, -0.18f);
        glVertex2f(0.595f, -0.14f);
        glVertex2f(0.573f, -0.14f);
        glColor3f(0.9f, 0.15f, 0.12f);
        glVertex2f(0.605f, -0.18f);
        glVertex2f(0.627f, -0.18f);
        glVertex2f(0.627f, -0.14f);
        glVertex2f(0.605f, -0.14f);
        glColor3f(1.0f, 0.71f, 0.0f);
        glVertex2f(0.637f, -0.18f);
        glVertex2f(0.66f, -0.18f);
        glVertex2f(0.66f, -0.14f);
        glVertex2f(0.637f, -0.14f);
        glColor3f(0.0f, 0.63f, 0.35f);
        glVertex2f(0.67f, -0.18f);
        glVertex2f(0.692f, -0.18f);
        glVertex2f(0.692f, -0.14f);
        glVertex2f(0.67f, -0.14f);
        glColor3f(0.04f, 0.36f, 1.0f);
        glVertex2f(0.702f, -0.18f);
        glVertex2f(0.725f, -0.18f);
        glVertex2f(0.725f, -0.14f);
        glVertex2f(0.702f, -0.14f);
        glEnd();

        // nicher tak er jinish
        glBegin(GL_QUADS);
        glColor3f(0.04f, 0.36f, 1.0f);
        glVertex2f(0.475f, -0.24f);
        glVertex2f(0.498f, -0.24f);
        glVertex2f(0.498f, -0.2f);
        glVertex2f(0.475f, -0.2f);
        glColor3f(0.9f, 0.15f, 0.12f);
        glVertex2f(0.508f, -0.24f);
        glVertex2f(0.53f, -0.24f);
        glVertex2f(0.53f, -0.2f);
        glVertex2f(0.508f, -0.2f);
        glColor3f(1.0f, 0.71f, 0.0f);
        glVertex2f(0.54f, -0.24f);
        glVertex2f(0.562f, -0.24f);
        glVertex2f(0.562f, -0.2f);
        glVertex2f(0.54f, -0.2f);
        glColor3f(0.0f, 0.63f, 0.35f);
        glVertex2f(0.573f, -0.24f);
        glVertex2f(0.595f, -0.24f);
        glVertex2f(0.595f, -0.2f);
        glVertex2f(0.573f, -0.2f);
        glColor3f(0.04f, 0.36f, 1.0f);
        glVertex2f(0.605f, -0.24f);
        glVertex2f(0.627f, -0.24f);
        glVertex2f(0.627f, -0.2f);
        glVertex2f(0.605f, -0.2f);
        glColor3f(0.9f, 0.15f, 0.12f);
        glVertex2f(0.637f, -0.24f);
        glVertex2f(0.66f, -0.24f);
        glVertex2f(0.66f, -0.2f);
        glVertex2f(0.637f, -0.2f);
        glColor3f(1.0f, 0.71f, 0.0f);
        glVertex2f(0.67f, -0.24f);
        glVertex2f(0.692f, -0.24f);
        glVertex2f(0.692f, -0.2f);
        glVertex2f(0.67f, -0.2f);
        glColor3f(0.0f, 0.63f, 0.35f);
        glVertex2f(0.702f, -0.24f);
        glVertex2f(0.725f, -0.24f);
        glVertex2f(0.725f, -0.2f);
        glVertex2f(0.702f, -0.2f);
        glEnd();

        // counter
        glColor3f(0.79f, 0.56f, 0.35f);
        glBegin(GL_QUADS);
            glVertex2f(0.45f, -0.32f);
            glVertex2f(0.75f, -0.32f);
            glVertex2f(0.75f, -0.248f);
            glVertex2f(0.45f, -0.248f);
        glEnd();

    }
    else {
        // dokan bondho (shutter)
        glColor3f(0.36f, 0.38f, 0.41f);
        glBegin(GL_QUADS);
            glVertex2f(0.462f, -0.32f);
            glVertex2f(0.738f, -0.32f);
            glVertex2f(0.738f, -0.128f);
            glVertex2f(0.462f, -0.128f);
        glEnd();
        glColor3f(0.24f, 0.25f, 0.28f);
        glBegin(GL_LINES);
            glVertex2f(0.462f, -0.148f);
            glVertex2f(0.738f, -0.148f);
            glVertex2f(0.462f, -0.168f);
            glVertex2f(0.738f, -0.168f);
            glVertex2f(0.462f, -0.188f);
            glVertex2f(0.738f, -0.188f);
            glVertex2f(0.462f, -0.208f);
            glVertex2f(0.738f, -0.208f);
            glVertex2f(0.462f, -0.228f);
            glVertex2f(0.738f, -0.228f);
            glVertex2f(0.462f, -0.248f);
            glVertex2f(0.738f, -0.248f);
            glVertex2f(0.462f, -0.268f);
            glVertex2f(0.738f, -0.268f);
            glVertex2f(0.462f, -0.288f);
            glVertex2f(0.738f, -0.288f);
            glVertex2f(0.462f, -0.308f);
            glVertex2f(0.738f, -0.308f);
        glEnd();
    }

    // ---------------- Nodi ----------------
    if (night == 0) glColor3f(0.12f, 0.56f, 1.0f);
    else            glColor3f(0.04f, 0.14f, 0.31f);
    glBegin(GL_QUADS);
        glVertex2f(-1.0f, -1.0f);
        glVertex2f(1.0f, -1.0f);
        glVertex2f(1.0f, -0.408f);
        glVertex2f(-1.0f, -0.408f);
    glEnd();

    // ---------------- Nodir srot ----------------
    if (night == 0) glColor3f(0.37f, 0.69f, 1.0f);
    else            glColor3f(0.12f, 0.24f, 0.45f);

    // durer dheu
    glPushMatrix();
    glTranslatef(srot_dure, 0.0f, 0.0f);
    glBegin(GL_LINES);
        glVertex2f(-1.02f, -0.46f);  glVertex2f(-0.98f, -0.46f);
        glVertex2f(-0.749f, -0.46f);  glVertex2f(-0.679f, -0.46f);
        glVertex2f(-0.454f, -0.46f);  glVertex2f(-0.404f, -0.46f);
        glVertex2f(-0.163f, -0.46f);  glVertex2f(-0.123f, -0.46f);
        glVertex2f(0.108f, -0.46f);  glVertex2f(0.178f, -0.46f);
        glVertex2f(0.404f, -0.46f);  glVertex2f(0.454f, -0.46f);
        glVertex2f(0.694f, -0.46f);  glVertex2f(0.734f, -0.46f);
        glVertex2f(-0.892f, -0.52f);  glVertex2f(-0.822f, -0.52f);
        glVertex2f(-0.596f, -0.52f);  glVertex2f(-0.546f, -0.52f);
        glVertex2f(-0.306f, -0.52f);  glVertex2f(-0.266f, -0.52f);
        glVertex2f(-0.035f, -0.52f);  glVertex2f(0.035f, -0.52f);
        glVertex2f(0.261f, -0.52f);  glVertex2f(0.311f, -0.52f);
        glVertex2f(0.551f, -0.52f);  glVertex2f(0.591f, -0.52f);
        glVertex2f(0.822f, -0.52f);  glVertex2f(0.892f, -0.52f);
    glEnd();
    glPopMatrix();

    // durer dheu (2nd bar)
    glPushMatrix();
    glTranslatef(srot_dure - 2.0f, 0.0f, 0.0f);
    glBegin(GL_LINES);
        glVertex2f(-1.02f, -0.46f);  glVertex2f(-0.98f, -0.46f);
        glVertex2f(-0.749f, -0.46f);  glVertex2f(-0.679f, -0.46f);
        glVertex2f(-0.454f, -0.46f);  glVertex2f(-0.404f, -0.46f);
        glVertex2f(-0.163f, -0.46f);  glVertex2f(-0.123f, -0.46f);
        glVertex2f(0.108f, -0.46f);  glVertex2f(0.178f, -0.46f);
        glVertex2f(0.404f, -0.46f);  glVertex2f(0.454f, -0.46f);
        glVertex2f(0.694f, -0.46f);  glVertex2f(0.734f, -0.46f);
        glVertex2f(-0.892f, -0.52f);  glVertex2f(-0.822f, -0.52f);
        glVertex2f(-0.596f, -0.52f);  glVertex2f(-0.546f, -0.52f);
        glVertex2f(-0.306f, -0.52f);  glVertex2f(-0.266f, -0.52f);
        glVertex2f(-0.035f, -0.52f);  glVertex2f(0.035f, -0.52f);
        glVertex2f(0.261f, -0.52f);  glVertex2f(0.311f, -0.52f);
        glVertex2f(0.551f, -0.52f);  glVertex2f(0.591f, -0.52f);
        glVertex2f(0.822f, -0.52f);  glVertex2f(0.892f, -0.52f);
    glEnd();
    glPopMatrix();

    // majhkhaner dheu
    glPushMatrix();
    glTranslatef(srot_majhe, 0.0f, 0.0f);
    glBegin(GL_LINES);
        glVertex2f(-0.92f, -0.6f);  glVertex2f(-0.84f, -0.6f);
        glVertex2f(-0.54f, -0.6f);  glVertex2f(-0.42f, -0.6f);
        glVertex2f(-0.11f, -0.6f);  glVertex2f(-0.05f, -0.6f);
        glVertex2f(0.28f, -0.6f);  glVertex2f(0.36f, -0.6f);
        glVertex2f(0.66f, -0.6f);  glVertex2f(0.78f, -0.6f);
        glVertex2f(-0.74f, -0.68f);  glVertex2f(-0.62f, -0.68f);
        glVertex2f(-0.31f, -0.68f);  glVertex2f(-0.25f, -0.68f);
        glVertex2f(0.08f, -0.68f);  glVertex2f(0.16f, -0.68f);
        glVertex2f(0.46f, -0.68f);  glVertex2f(0.58f, -0.68f);
        glVertex2f(0.89f, -0.68f);  glVertex2f(0.95f, -0.68f);
        glVertex2f(-0.99f, -0.75f);  glVertex2f(-0.93f, -0.75f);
        glVertex2f(-0.6f, -0.75f);  glVertex2f(-0.52f, -0.75f);
        glVertex2f(-0.22f, -0.75f);  glVertex2f(-0.1f, -0.75f);
        glVertex2f(0.21f, -0.75f);  glVertex2f(0.27f, -0.75f);
        glVertex2f(0.6f, -0.75f);  glVertex2f(0.68f, -0.75f);
    glEnd();
    glPopMatrix();

    // majhkhaner dheu (2nd bar)
    glPushMatrix();
    glTranslatef(srot_majhe - 2.0f, 0.0f, 0.0f);
    glBegin(GL_LINES);
        glVertex2f(-0.92f, -0.6f);  glVertex2f(-0.84f, -0.6f);
        glVertex2f(-0.54f, -0.6f);  glVertex2f(-0.42f, -0.6f);
        glVertex2f(-0.11f, -0.6f);  glVertex2f(-0.05f, -0.6f);
        glVertex2f(0.28f, -0.6f);  glVertex2f(0.36f, -0.6f);
        glVertex2f(0.66f, -0.6f);  glVertex2f(0.78f, -0.6f);
        glVertex2f(-0.74f, -0.68f);  glVertex2f(-0.62f, -0.68f);
        glVertex2f(-0.31f, -0.68f);  glVertex2f(-0.25f, -0.68f);
        glVertex2f(0.08f, -0.68f);  glVertex2f(0.16f, -0.68f);
        glVertex2f(0.46f, -0.68f);  glVertex2f(0.58f, -0.68f);
        glVertex2f(0.89f, -0.68f);  glVertex2f(0.95f, -0.68f);
        glVertex2f(-0.99f, -0.75f);  glVertex2f(-0.93f, -0.75f);
        glVertex2f(-0.6f, -0.75f);  glVertex2f(-0.52f, -0.75f);
        glVertex2f(-0.22f, -0.75f);  glVertex2f(-0.1f, -0.75f);
        glVertex2f(0.21f, -0.75f);  glVertex2f(0.27f, -0.75f);
        glVertex2f(0.6f, -0.75f);  glVertex2f(0.68f, -0.75f);
    glEnd();
    glPopMatrix();

    // kacher dheu
    glPushMatrix();
    glTranslatef(srot_kache, 0.0f, 0.0f);
    glBegin(GL_LINES);
        glVertex2f(-0.995f, -0.84f);  glVertex2f(-0.855f, -0.84f);
        glVertex2f(-0.475f, -0.84f);  glVertex2f(-0.375f, -0.84f);
        glVertex2f(-0.015f, -0.84f);  glVertex2f(0.165f, -0.84f);
        glVertex2f(0.505f, -0.84f);  glVertex2f(0.645f, -0.84f);
        glVertex2f(-0.725f, -0.93f);  glVertex2f(-0.625f, -0.93f);
        glVertex2f(-0.265f, -0.93f);  glVertex2f(-0.085f, -0.93f);
        glVertex2f(0.255f, -0.93f);  glVertex2f(0.395f, -0.93f);
        glVertex2f(0.775f, -0.93f);  glVertex2f(0.875f, -0.93f);
    glEnd();
    glPopMatrix();

    // kacher dheu (2nd bar)
    glPushMatrix();
    glTranslatef(srot_kache - 2.0f, 0.0f, 0.0f);
    glBegin(GL_LINES);
        glVertex2f(-0.995f, -0.84f);  glVertex2f(-0.855f, -0.84f);
        glVertex2f(-0.475f, -0.84f);  glVertex2f(-0.375f, -0.84f);
        glVertex2f(-0.015f, -0.84f);  glVertex2f(0.165f, -0.84f);
        glVertex2f(0.505f, -0.84f);  glVertex2f(0.645f, -0.84f);
        glVertex2f(-0.725f, -0.93f);  glVertex2f(-0.625f, -0.93f);
        glVertex2f(-0.265f, -0.93f);  glVertex2f(-0.085f, -0.93f);
        glVertex2f(0.255f, -0.93f);  glVertex2f(0.395f, -0.93f);
        glVertex2f(0.775f, -0.93f);  glVertex2f(0.875f, -0.93f);
    glEnd();
    glPopMatrix();

    // ---------------- Panir upor surjo/chander alo r chhaya ----------------
    if (rain == 0) {
        float alo_r, alo_g, alo_b, kotota, alo_x;
        if (night == 0) {
            // din
            alo_r = 1.0f; alo_g = 0.67f + 0.27f * surjer_alo; alo_b = 0.35f + 0.27f * surjer_alo;
            kotota = 1.0f;
            alo_x = sunX;
            if (sunY < 0.4f) kotota = 0.0f;
        }
        else {
            // rat
            alo_r = 0.04f + 0.75f * rater_alo; alo_g = 0.14f + 0.69f * rater_alo; alo_b = 0.31f + 0.59f * rater_alo;
            kotota = 0.8f;
            alo_x = moonX;
            if (moonY < 0.4f) kotota = 0.0f;
        }
        if (kotota > 0.0f) {
            glColor3f(alo_r, alo_g, alo_b);
            glBegin(GL_LINES);
            for (int i = 0; i < 9; i++) {
                float y = -0.45f - i * 0.035f;
                float lomba = (0.09f - i * 0.006f) * kotota
                              * (0.6f + 0.4f * sin(dheu_kapa * 1.5f + i * 1.3f));
                glVertex2f(alo_x - lomba, y);
                glVertex2f(alo_x + lomba, y);
            }
            glEnd();
        }
    }

    // ---------------- Nodir paar ----------------
    if (night == 0) glColor3f(0.59f, 0.45f, 0.27f);
    else            glColor3f(0.24f, 0.19f, 0.13f);
    glBegin(GL_QUADS);
        glVertex2f(-1.0f, -0.43f);
        glVertex2f(1.0f, -0.43f);
        glVertex2f(1.0f, -0.405f);
        glVertex2f(-1.0f, -0.405f);
    glEnd();

    // ---------------- Ghat ----------------
    if (night == 0) glColor3f(0.55f, 0.37f, 0.22f);
    else            glColor3f(0.25f, 0.18f, 0.11f);
    glBegin(GL_QUADS);
        glVertex2f(-0.1f, -0.44f);   glVertex2f(0.13f, -0.44f);   glVertex2f(0.13f, -0.405f);  glVertex2f(-0.1f, -0.405f);
        glVertex2f(-0.08f, -0.47f);  glVertex2f(0.11f, -0.47f);   glVertex2f(0.11f, -0.44f);   glVertex2f(-0.08f, -0.44f);
        glVertex2f(-0.06f, -0.5f);   glVertex2f(0.09f, -0.5f);    glVertex2f(0.09f, -0.47f);   glVertex2f(-0.06f, -0.47f);
    glEnd();
    // sinrir dag
    if (night == 0) glColor3f(0.39f, 0.25f, 0.14f);
    else            glColor3f(0.18f, 0.12f, 0.07f);
    glBegin(GL_LINES);
        glVertex2f(-0.1f, -0.44f);   glVertex2f(0.13f, -0.44f);
        glVertex2f(-0.08f, -0.47f);  glVertex2f(0.11f, -0.47f);
    glEnd();
    // nowka badhar khuti
    glBegin(GL_QUADS);
        glVertex2f(0.14f, -0.49f);   glVertex2f(0.155f, -0.49f);  glVertex2f(0.155f, -0.42f);  glVertex2f(0.14f, -0.42f);
    glEnd();

    // ghat e badha nowka ar dori
    glPushMatrix();
    glTranslatef(0.3f, -0.48f, 0.0f);
    glColor3f(0.47f, 0.31f, 0.18f);

    // nowkar majher ongsho
    glBegin(GL_QUADS);
    glVertex2f(-0.1f,   0.0f);
    glVertex2f( 0.1f,   0.0f);
    glVertex2f( 0.08f, -0.06f);
    glVertex2f(-0.08f, -0.06f);
    glEnd();

    // dui pasher matha
    glBegin(GL_TRIANGLES);
    glVertex2f(-0.1f, 0.0f);   glVertex2f(-0.14f, 0.03f);  glVertex2f(-0.08f, -0.06f);
    glVertex2f( 0.1f, 0.0f);   glVertex2f( 0.14f, 0.03f);  glVertex2f( 0.08f, -0.06f);
    glEnd();

    // nowkar gaye dag
    glColor3f(0.87f, 0.72f, 0.53f);
    glBegin(GL_LINES);
    glVertex2f(-0.095f, -0.02f);
    glVertex2f( 0.095f, -0.02f);
    glEnd();

    // chhoi
    glColor3f(0.79f, 0.64f, 0.42f);
    glBegin(GL_POLYGON);
    for (int angle = 0; angle <= 180; angle++)
    {
        float rad = angle * 3.1416 / 180;
        float x = 0.06 * cos(rad);
        float y = 0.04 * sin(rad);
        glVertex2f(x, y);
    }
    glEnd();

    // chhoi er gaye dag
    glColor3f(0.59f, 0.43f, 0.24f);
    glBegin(GL_LINES);
    glVertex2f(-0.02f, 0.0f); glVertex2f(-0.02f, 0.037f);
    glVertex2f( 0.02f, 0.0f); glVertex2f( 0.02f, 0.037f);
    glEnd();
    glPopMatrix();
    glColor3f(0.78f, 0.71f, 0.55f);
    glBegin(GL_LINES);
        glVertex2f(0.148f, -0.44f);
        glVertex2f(0.18f, -0.475f);
    glEnd();

    // ---------------- Cholonto nowka ----------------
    if (night == 0 && rain == 0 && bhor == 0) {
        // 1st nowka (bam theke dane)
        glPushMatrix();
        glTranslatef(position, -0.58f, 0.0f);
        if (night == 0) glColor3f(0.88f, 0.94f, 1.0f);
        else            glColor3f(0.27f, 0.43f, 0.67f);
        // panir dag
        glBegin(GL_LINES);
        glVertex2f(-0.06f, -0.06f);   glVertex2f(-0.17f, -0.06f);
        glVertex2f(-0.2f, -0.06f);    glVertex2f(-0.25f, -0.06f);
        glVertex2f(-0.28f, -0.06f);   glVertex2f(-0.3f, -0.06f);
        glVertex2f(-0.12f, -0.075f);  glVertex2f(-0.2f, -0.075f);
        glVertex2f(0.1f, -0.055f);    glVertex2f(0.14f, -0.055f);
        glEnd();
        glColor3f(0.42f, 0.24f, 0.12f);

        // nowkar majher ongsho
        glBegin(GL_QUADS);
        glVertex2f(-0.1f,   0.0f);
        glVertex2f( 0.1f,   0.0f);
        glVertex2f( 0.08f, -0.06f);
        glVertex2f(-0.08f, -0.06f);
        glEnd();

        // dui pasher matha
        glBegin(GL_TRIANGLES);
        glVertex2f(-0.1f, 0.0f);   glVertex2f(-0.14f, 0.03f);  glVertex2f(-0.08f, -0.06f);
        glVertex2f( 0.1f, 0.0f);   glVertex2f( 0.14f, 0.03f);  glVertex2f( 0.08f, -0.06f);
        glEnd();

        // nowkar gaye dag
        glColor3f(0.87f, 0.72f, 0.53f);
        glBegin(GL_LINES);
        glVertex2f(-0.095f, -0.02f);
        glVertex2f( 0.095f, -0.02f);
        glEnd();

        // chhoi
        glColor3f(0.79f, 0.64f, 0.42f);
        glBegin(GL_POLYGON);
        for (int angle = 0; angle <= 180; angle++)
        {
            float rad = angle * 3.1416 / 180;
            float x = 0.06 * cos(rad);
            float y = 0.04 * sin(rad);
            glVertex2f(x, y);
        }
        glEnd();

        // chhoi er gaye dag
        glColor3f(0.59f, 0.43f, 0.24f);
        glBegin(GL_LINES);
        glVertex2f(-0.02f, 0.0f); glVertex2f(-0.02f, 0.037f);
        glVertex2f( 0.02f, 0.0f); glVertex2f( 0.02f, 0.037f);
        glEnd();
        // majhi: matha
        glColor3f(0.13f, 0.13f, 0.13f);
        glBegin(GL_POLYGON);
        for (int angle = 0; angle <= 360; angle++)
        {
            float rad = angle * 3.1416 / 180;
            float x = 0.015f * cos(rad) * 0.625;
            float y = 0.015f * sin(rad);
            glVertex2f(-0.08f + x, 0.075f + y);
        }
        glEnd();
        // majhi: shorir
        glColor3f(0.24f, 0.35f, 0.59f);
        glBegin(GL_QUADS);
            glVertex2f(-0.09f, 0.005f);
            glVertex2f(-0.07f, 0.005f);
            glVertex2f(-0.072f, 0.06f);
            glVertex2f(-0.088f, 0.06f);
        glEnd();
        // majhi: haat ar pa
        glColor3f(0.13f, 0.13f, 0.13f);
        glBegin(GL_LINES);
            glVertex2f(-0.08f, 0.008f);  glVertex2f(-0.055f, 0.022f);
            glVertex2f(-0.055f, 0.022f);  glVertex2f(-0.05f, 0.0f);
            glVertex2f(-0.08f, 0.05f);  glVertex2f(-0.056f, 0.026f);
        glEnd();
        glPopMatrix();

        // 2nd nowka (dan theke bame)
        glPushMatrix();
        glTranslatef(position2, -0.7f, 0.0f);
        if (night == 0) glColor3f(0.88f, 0.94f, 1.0f);
        else            glColor3f(0.27f, 0.43f, 0.67f);
        // panir dag
        glBegin(GL_LINES);
        glVertex2f(0.06f, -0.06f);    glVertex2f(0.17f, -0.06f);
        glVertex2f(0.2f, -0.06f);     glVertex2f(0.25f, -0.06f);
        glVertex2f(0.28f, -0.06f);    glVertex2f(0.3f, -0.06f);
        glVertex2f(0.12f, -0.075f);   glVertex2f(0.2f, -0.075f);
        glVertex2f(-0.1f, -0.055f);   glVertex2f(-0.14f, -0.055f);
        glEnd();
        glColor3f(0.54f, 0.35f, 0.2f);

        // nowkar majher ongsho
        glBegin(GL_QUADS);
        glVertex2f(-0.1f,   0.0f);
        glVertex2f( 0.1f,   0.0f);
        glVertex2f( 0.08f, -0.06f);
        glVertex2f(-0.08f, -0.06f);
        glEnd();

        // dui pasher matha
        glBegin(GL_TRIANGLES);
        glVertex2f(-0.1f, 0.0f);   glVertex2f(-0.14f, 0.03f);  glVertex2f(-0.08f, -0.06f);
        glVertex2f( 0.1f, 0.0f);   glVertex2f( 0.14f, 0.03f);  glVertex2f( 0.08f, -0.06f);
        glEnd();

        // nowkar gaye dag
        glColor3f(0.87f, 0.72f, 0.53f);
        glBegin(GL_LINES);
        glVertex2f(-0.095f, -0.02f);
        glVertex2f( 0.095f, -0.02f);
        glEnd();

        // chhoi
        glColor3f(0.79f, 0.64f, 0.42f);
        glBegin(GL_POLYGON);
        for (int angle = 0; angle <= 180; angle++)
        {
            float rad = angle * 3.1416 / 180;
            float x = 0.06 * cos(rad);
            float y = 0.04 * sin(rad);
            glVertex2f(x, y);
        }
        glEnd();

        // chhoi er gaye dag
        glColor3f(0.59f, 0.43f, 0.24f);
        glBegin(GL_LINES);
        glVertex2f(-0.02f, 0.0f); glVertex2f(-0.02f, 0.037f);
        glVertex2f( 0.02f, 0.0f); glVertex2f( 0.02f, 0.037f);
        glEnd();
        // majhi: matha
        glColor3f(0.13f, 0.13f, 0.13f);
        glBegin(GL_POLYGON);
        for (int angle = 0; angle <= 360; angle++)
        {
            float rad = angle * 3.1416 / 180;
            float x = 0.015f * cos(rad) * 0.625;
            float y = 0.015f * sin(rad);
            glVertex2f(0.08f + x, 0.075f + y);
        }
        glEnd();
        // majhi: shorir
        glColor3f(0.24f, 0.35f, 0.59f);
        glBegin(GL_QUADS);
            glVertex2f(0.07f, 0.005f);
            glVertex2f(0.09f, 0.005f);
            glVertex2f(0.088f, 0.06f);
            glVertex2f(0.072f, 0.06f);
        glEnd();
        // majhi: haat ar pa
        glColor3f(0.13f, 0.13f, 0.13f);
        glBegin(GL_LINES);
            glVertex2f(0.08f, 0.008f);  glVertex2f(0.055f, 0.022f);
            glVertex2f(0.055f, 0.022f);  glVertex2f(0.05f, 0.0f);
            glVertex2f(0.08f, 0.05f);  glVertex2f(0.056f, 0.026f);
        glEnd();
        glPopMatrix();

        // 3rd nowka (bam theke dane)
        glPushMatrix();
        glTranslatef(position3, -0.82f, 0.0f);
        if (night == 0) glColor3f(0.88f, 0.94f, 1.0f);
        else            glColor3f(0.27f, 0.43f, 0.67f);
        // panir dag
        glBegin(GL_LINES);
        glVertex2f(-0.06f, -0.06f);   glVertex2f(-0.17f, -0.06f);
        glVertex2f(-0.2f, -0.06f);    glVertex2f(-0.25f, -0.06f);
        glVertex2f(-0.28f, -0.06f);   glVertex2f(-0.3f, -0.06f);
        glVertex2f(-0.12f, -0.075f);  glVertex2f(-0.2f, -0.075f);
        glVertex2f(0.1f, -0.055f);    glVertex2f(0.14f, -0.055f);
        glEnd();
        glColor3f(0.36f, 0.25f, 0.2f);

        // nowkar majher ongsho
        glBegin(GL_QUADS);
        glVertex2f(-0.1f,   0.0f);
        glVertex2f( 0.1f,   0.0f);
        glVertex2f( 0.08f, -0.06f);
        glVertex2f(-0.08f, -0.06f);
        glEnd();

        // dui pasher matha
        glBegin(GL_TRIANGLES);
        glVertex2f(-0.1f, 0.0f);   glVertex2f(-0.14f, 0.03f);  glVertex2f(-0.08f, -0.06f);
        glVertex2f( 0.1f, 0.0f);   glVertex2f( 0.14f, 0.03f);  glVertex2f( 0.08f, -0.06f);
        glEnd();

        // nowkar gaye dag
        glColor3f(0.87f, 0.72f, 0.53f);
        glBegin(GL_LINES);
        glVertex2f(-0.095f, -0.02f);
        glVertex2f( 0.095f, -0.02f);
        glEnd();

        // chhoi
        glColor3f(0.79f, 0.64f, 0.42f);
        glBegin(GL_POLYGON);
        for (int angle = 0; angle <= 180; angle++)
        {
            float rad = angle * 3.1416 / 180;
            float x = 0.06 * cos(rad);
            float y = 0.04 * sin(rad);
            glVertex2f(x, y);
        }
        glEnd();

        // chhoi er gaye dag
        glColor3f(0.59f, 0.43f, 0.24f);
        glBegin(GL_LINES);
        glVertex2f(-0.02f, 0.0f); glVertex2f(-0.02f, 0.037f);
        glVertex2f( 0.02f, 0.0f); glVertex2f( 0.02f, 0.037f);
        glEnd();
        // majhi: matha
        glColor3f(0.13f, 0.13f, 0.13f);
        glBegin(GL_POLYGON);
        for (int angle = 0; angle <= 360; angle++)
        {
            float rad = angle * 3.1416 / 180;
            float x = 0.015f * cos(rad) * 0.625;
            float y = 0.015f * sin(rad);
            glVertex2f(-0.08f + x, 0.075f + y);
        }
        glEnd();
        // majhi: shorir
        glColor3f(0.24f, 0.35f, 0.59f);
        glBegin(GL_QUADS);
            glVertex2f(-0.09f, 0.005f);
            glVertex2f(-0.07f, 0.005f);
            glVertex2f(-0.072f, 0.06f);
            glVertex2f(-0.088f, 0.06f);
        glEnd();
        // majhi: haat ar pa
        glColor3f(0.13f, 0.13f, 0.13f);
        glBegin(GL_LINES);
            glVertex2f(-0.08f, 0.008f);  glVertex2f(-0.055f, 0.022f);
            glVertex2f(-0.055f, 0.022f);  glVertex2f(-0.05f, 0.0f);
            glVertex2f(-0.08f, 0.05f);  glVertex2f(-0.056f, 0.026f);
        glEnd();
        glPopMatrix();

        // 4th nowka (dan theke bame)
        glPushMatrix();
        glTranslatef(position4, -0.92f, 0.0f);
        if (night == 0) glColor3f(0.88f, 0.94f, 1.0f);
        else            glColor3f(0.27f, 0.43f, 0.67f);
        // panir dag
        glBegin(GL_LINES);
        glVertex2f(0.06f, -0.06f);    glVertex2f(0.17f, -0.06f);
        glVertex2f(0.2f, -0.06f);     glVertex2f(0.25f, -0.06f);
        glVertex2f(0.28f, -0.06f);    glVertex2f(0.3f, -0.06f);
        glVertex2f(0.12f, -0.075f);   glVertex2f(0.2f, -0.075f);
        glVertex2f(-0.1f, -0.055f);   glVertex2f(-0.14f, -0.055f);
        glEnd();
        glColor3f(0.47f, 0.28f, 0.16f);

        // nowkar majher ongsho
        glBegin(GL_QUADS);
        glVertex2f(-0.1f,   0.0f);
        glVertex2f( 0.1f,   0.0f);
        glVertex2f( 0.08f, -0.06f);
        glVertex2f(-0.08f, -0.06f);
        glEnd();

        // dui pasher matha
        glBegin(GL_TRIANGLES);
        glVertex2f(-0.1f, 0.0f);   glVertex2f(-0.14f, 0.03f);  glVertex2f(-0.08f, -0.06f);
        glVertex2f( 0.1f, 0.0f);   glVertex2f( 0.14f, 0.03f);  glVertex2f( 0.08f, -0.06f);
        glEnd();

        // nowkar gaye dag
        glColor3f(0.87f, 0.72f, 0.53f);
        glBegin(GL_LINES);
        glVertex2f(-0.095f, -0.02f);
        glVertex2f( 0.095f, -0.02f);
        glEnd();

        // chhoi
        glColor3f(0.79f, 0.64f, 0.42f);
        glBegin(GL_POLYGON);
        for (int angle = 0; angle <= 180; angle++)
        {
            float rad = angle * 3.1416 / 180;
            float x = 0.06 * cos(rad);
            float y = 0.04 * sin(rad);
            glVertex2f(x, y);
        }
        glEnd();

        // chhoi er gaye dag
        glColor3f(0.59f, 0.43f, 0.24f);
        glBegin(GL_LINES);
        glVertex2f(-0.02f, 0.0f); glVertex2f(-0.02f, 0.037f);
        glVertex2f( 0.02f, 0.0f); glVertex2f( 0.02f, 0.037f);
        glEnd();
        // majhi: matha
        glColor3f(0.13f, 0.13f, 0.13f);
        glBegin(GL_POLYGON);
        for (int angle = 0; angle <= 360; angle++)
        {
            float rad = angle * 3.1416 / 180;
            float x = 0.015f * cos(rad) * 0.625;
            float y = 0.015f * sin(rad);
            glVertex2f(0.08f + x, 0.075f + y);
        }
        glEnd();
        // majhi: shorir
        glColor3f(0.24f, 0.35f, 0.59f);
        glBegin(GL_QUADS);
            glVertex2f(0.07f, 0.005f);
            glVertex2f(0.09f, 0.005f);
            glVertex2f(0.088f, 0.06f);
            glVertex2f(0.072f, 0.06f);
        glEnd();
        // majhi: haat ar pa
        glColor3f(0.13f, 0.13f, 0.13f);
        glBegin(GL_LINES);
            glVertex2f(0.08f, 0.008f);  glVertex2f(0.055f, 0.022f);
            glVertex2f(0.055f, 0.022f);  glVertex2f(0.05f, 0.0f);
            glVertex2f(0.08f, 0.05f);  glVertex2f(0.056f, 0.026f);
        glEnd();
        glPopMatrix();
    }

    // ---------------- Dokaner shamne 4 jon manush ----------------
    if (night == 0 && rain == 0 && bhor == 0) {
        // 1st manush (lal jama)
        // matha
        glColor3f(0.13f, 0.13f, 0.13f);
        glBegin(GL_POLYGON);
        for (int angle = 0; angle <= 360; angle++)
        {
            float rad = angle * 3.1416 / 180;
            float x = 0.018f * cos(rad) * 0.625;
            float y = 0.018f * sin(rad);
            glVertex2f(0.48f + x, -0.262f + y);
        }
        glEnd();
        // jama
        glColor3f(0.78f, 0.2f, 0.2f);
        glBegin(GL_QUADS);
            glVertex2f(0.464f, -0.347f);
            glVertex2f(0.496f, -0.347f);
            glVertex2f(0.492f, -0.28f);
            glVertex2f(0.468f, -0.28f);
        glEnd();
        // haat ar pa
        glColor3f(0.13f, 0.13f, 0.13f);
        glBegin(GL_LINES);
            // bam pa
            glVertex2f(0.473f, -0.347f);  glVertex2f(0.468f, -0.392f);
            // dan pa
            glVertex2f(0.487f, -0.347f);  glVertex2f(0.492f, -0.392f);
            // bam haat
            glVertex2f(0.468f, -0.287f);  glVertex2f(0.456f, -0.332f);
            // dan haat
            glVertex2f(0.492f, -0.287f);  glVertex2f(0.506f, -0.328f);
        glEnd();
        // jhola er dori
        glColor3f(0.47f, 0.33f, 0.16f);
        glBegin(GL_LINES);
            glVertex2f(0.506f, -0.328f);  glVertex2f(0.499f, -0.347f);
            glVertex2f(0.506f, -0.328f);  glVertex2f(0.513f, -0.347f);
        glEnd();
        // jhola
        glColor3f(0.8f, 0.67f, 0.43f);
        glBegin(GL_QUADS);
            glVertex2f(0.496f, -0.38f);
            glVertex2f(0.516f, -0.38f);
            glVertex2f(0.516f, -0.347f);
            glVertex2f(0.496f, -0.347f);
        glEnd();

        // 2nd manush (nil jama)
        // matha
        glColor3f(0.13f, 0.13f, 0.13f);
        glBegin(GL_POLYGON);
        for (int angle = 0; angle <= 360; angle++)
        {
            float rad = angle * 3.1416 / 180;
            float x = 0.018f * cos(rad) * 0.625;
            float y = 0.018f * sin(rad);
            glVertex2f(0.555f + x, -0.262f + y);
        }
        glEnd();
        // jama
        glColor3f(0.16f, 0.35f, 0.71f);
        glBegin(GL_QUADS);
            glVertex2f(0.539f, -0.347f);
            glVertex2f(0.571f, -0.347f);
            glVertex2f(0.567f, -0.28f);
            glVertex2f(0.543f, -0.28f);
        glEnd();
        // haat ar pa
        glColor3f(0.13f, 0.13f, 0.13f);
        glBegin(GL_LINES);
            // bam pa
            glVertex2f(0.548f, -0.347f);  glVertex2f(0.543f, -0.392f);
            // dan pa
            glVertex2f(0.562f, -0.347f);  glVertex2f(0.567f, -0.392f);
            // bam haat
            glVertex2f(0.543f, -0.287f);  glVertex2f(0.531f, -0.332f);
            // dan haat
            glVertex2f(0.567f, -0.287f);  glVertex2f(0.581f, -0.328f);
        glEnd();
        // jhola er dori
        glColor3f(0.47f, 0.33f, 0.16f);
        glBegin(GL_LINES);
            glVertex2f(0.581f, -0.328f);  glVertex2f(0.574f, -0.347f);
            glVertex2f(0.581f, -0.328f);  glVertex2f(0.588f, -0.347f);
        glEnd();
        // jhola
        glColor3f(0.8f, 0.67f, 0.43f);
        glBegin(GL_QUADS);
            glVertex2f(0.571f, -0.38f);
            glVertex2f(0.591f, -0.38f);
            glVertex2f(0.591f, -0.347f);
            glVertex2f(0.571f, -0.347f);
        glEnd();

        // 3rd manush (holud jama)
        // matha
        glColor3f(0.13f, 0.13f, 0.13f);
        glBegin(GL_POLYGON);
        for (int angle = 0; angle <= 360; angle++)
        {
            float rad = angle * 3.1416 / 180;
            float x = 0.018f * cos(rad) * 0.625;
            float y = 0.018f * sin(rad);
            glVertex2f(0.63f + x, -0.262f + y);
        }
        glEnd();
        // jama
        glColor3f(0.9f, 0.63f, 0.12f);
        glBegin(GL_QUADS);
            glVertex2f(0.614f, -0.347f);
            glVertex2f(0.646f, -0.347f);
            glVertex2f(0.642f, -0.28f);
            glVertex2f(0.618f, -0.28f);
        glEnd();
        // haat ar pa
        glColor3f(0.13f, 0.13f, 0.13f);
        glBegin(GL_LINES);
            // bam pa
            glVertex2f(0.623f, -0.347f);  glVertex2f(0.618f, -0.392f);
            // dan pa
            glVertex2f(0.637f, -0.347f);  glVertex2f(0.642f, -0.392f);
            // bam haat
            glVertex2f(0.618f, -0.287f);  glVertex2f(0.606f, -0.332f);
            // dan haat
            glVertex2f(0.642f, -0.287f);  glVertex2f(0.656f, -0.328f);
        glEnd();
        // jhola er dori
        glColor3f(0.47f, 0.33f, 0.16f);
        glBegin(GL_LINES);
            glVertex2f(0.656f, -0.328f);  glVertex2f(0.649f, -0.347f);
            glVertex2f(0.656f, -0.328f);  glVertex2f(0.663f, -0.347f);
        glEnd();
        // jhola
        glColor3f(0.8f, 0.67f, 0.43f);
        glBegin(GL_QUADS);
            glVertex2f(0.646f, -0.38f);
            glVertex2f(0.666f, -0.38f);
            glVertex2f(0.666f, -0.347f);
            glVertex2f(0.646f, -0.347f);
        glEnd();

        // 4th manush (sobuj jama)
        // matha
        glColor3f(0.13f, 0.13f, 0.13f);
        glBegin(GL_POLYGON);
        for (int angle = 0; angle <= 360; angle++)
        {
            float rad = angle * 3.1416 / 180;
            float x = 0.018f * cos(rad) * 0.625;
            float y = 0.018f * sin(rad);
            glVertex2f(0.705f + x, -0.262f + y);
        }
        glEnd();
        // jama
        glColor3f(0.16f, 0.55f, 0.27f);
        glBegin(GL_QUADS);
            glVertex2f(0.689f, -0.347f);
            glVertex2f(0.721f, -0.347f);
            glVertex2f(0.717f, -0.28f);
            glVertex2f(0.693f, -0.28f);
        glEnd();
        // haat ar pa
        glColor3f(0.13f, 0.13f, 0.13f);
        glBegin(GL_LINES);
            // bam pa
            glVertex2f(0.698f, -0.347f);  glVertex2f(0.693f, -0.392f);
            // dan pa
            glVertex2f(0.712f, -0.347f);  glVertex2f(0.717f, -0.392f);
            // bam haat
            glVertex2f(0.693f, -0.287f);  glVertex2f(0.681f, -0.332f);
            // dan haat
            glVertex2f(0.717f, -0.287f);  glVertex2f(0.731f, -0.328f);
        glEnd();
        // jhola er dori
        glColor3f(0.47f, 0.33f, 0.16f);
        glBegin(GL_LINES);
            glVertex2f(0.731f, -0.328f);  glVertex2f(0.724f, -0.347f);
            glVertex2f(0.731f, -0.328f);  glVertex2f(0.738f, -0.347f);
        glEnd();
        // jhola
        glColor3f(0.8f, 0.67f, 0.43f);
        glBegin(GL_QUADS);
            glVertex2f(0.721f, -0.38f);
            glVertex2f(0.741f, -0.38f);
            glVertex2f(0.741f, -0.347f);
            glVertex2f(0.721f, -0.347f);
        glEnd();
    }




    // ======================= Pallobi Roy =======================
    // ---------------- Bristi ----------------
    if (rain == 1) {
        if (night == 0) glColor3f(0.86f, 0.9f, 1.0f);
        else            glColor3f(0.55f, 0.59f, 0.71f);
        glPushMatrix();
        glTranslatef(rainPos * 0.667f, rainPos, 0.0f);
        glBegin(GL_LINES);
        for (float x = -1.0f; x < 1.15f; x += 0.1f) {
            for (float y = -1.0f; y < 1.2f; y += 0.15f) {
                glVertex2f(x, y);
                glVertex2f(x - 0.033f, y - 0.05f);
            }
        }
        for (float x = -0.95f; x < 1.15f; x += 0.1f) {
            for (float y = -0.925f; y < 1.2f; y += 0.15f) {
                glVertex2f(x, y);
                glVertex2f(x - 0.033f, y - 0.05f);
            }
        }
        glEnd();
        glPopMatrix();
    }

    glutSwapBuffers();
    glFlush();
}




// ======================= Mahir Mohtab Ayman =======================
// ======================= Sound =======================
void sound()
{
    if (rain == 1) {
        if (bajche != 4) {
            PlaySound("D:\\AIUB\\FALL 26-27\\COMPUTER GRAPHICS\\project\\Graphics_Project\\bristi.wav", NULL, SND_ASYNC|SND_FILENAME|SND_LOOP);
            bajche = 4;
        }
    }
    else if (night == 1) {
        if (bajche != 3) {
            PlaySound("D:\\AIUB\\FALL 26-27\\COMPUTER GRAPHICS\\project\\Graphics_Project\\rat.wav", NULL, SND_ASYNC|SND_FILENAME|SND_LOOP);
            bajche = 3;
        }
    }
    else if (bhor == 1) {
        // bhor
        if (bajche != 1) {
            PlaySound("D:\\AIUB\\FALL 26-27\\COMPUTER GRAPHICS\\project\\Graphics_Project\\pakhi.wav", NULL, SND_ASYNC|SND_FILENAME|SND_LOOP);
            bajche = 1;
        }
    }
    else {
        // din
        if (bajche != 2) {
            PlaySound("D:\\AIUB\\FALL 26-27\\COMPUTER GRAPHICS\\project\\Graphics_Project\\nodi.wav", NULL, SND_ASYNC|SND_FILENAME|SND_LOOP);
            bajche = 2;
        }
    }
}


// ======================= Keyboard =======================
// Up arrow = double speed, Down arrow = normal speed
void SpecialInput(int key, int x, int y)
{
    switch(key)
    {
    case GLUT_KEY_UP:
        update_somoy = 25;
        break;
    case GLUT_KEY_DOWN:
        update_somoy = 50;
        break;
    }
    glutPostRedisplay();
}


// Mouse: left click = bristi shuru, right click = bristi bondho
void handleMouse(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON && rain == 0) {
        rain = 1;
        sound();
    }
    if (button == GLUT_RIGHT_BUTTON && rain == 1) {
        rain = 0;
        sound();
    }
    glutPostRedisplay();
}





// ======================= Md Zahidul Islam =======================
// ======================= 3 ta Scene =======================
void display();
void display3();
void display5();

// ---------------- Scene 3: Rat ----------------
void disback(int val) {
    night = 0;
    bhor = 1;
    surjer_kon = 180.0f;
    surjer_alo = 0.0f;
    scene_somoy = 0;
    timer_deya = 0;
    glutDisplayFunc(display);
    sound();
}

void display5() {
    drawGram();
    glutSpecialFunc(SpecialInput);
    if (timer_deya == 0) {
        glutTimerFunc(rat_sec * update_somoy * 20, disback, 0);
        timer_deya = 1;
    }
}

// ---------------- Scene 2: Din ----------------
void display4(int val) {
    night = 1;
    bhor = 0;
    chander_kon = 180.0f;
    rater_alo = 0.0f;
    scene_somoy = 0;
    timer_deya = 0;
    glutDisplayFunc(display5);
    sound();
}

void display3() {
    drawGram();
    glutSpecialFunc(SpecialInput);
    if (timer_deya == 0) {
        glutTimerFunc(din_sec * update_somoy * 20, display4, 0);
        timer_deya = 1;
    }
}

// ---------------- Scene 1: Bhor ----------------
void display2(int val) {
    night = 0;
    bhor = 0;
    surjer_kon = 150.0f;
    surjer_alo = 1.0f;
    shondhya = 0.0f;
    scene_somoy = 0;
    timer_deya = 0;
    glutDisplayFunc(display3);
    sound();
}

void display() {
    drawGram();
    glutSpecialFunc(SpecialInput);
    if (timer_deya == 0) {
        glutTimerFunc(bhor_sec * update_somoy * 20, display2, 0);
        timer_deya = 1;
    }
}


int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(800, 500);
    glutInitWindowPosition(50, 50);
    glutCreateWindow("Village Scenario");
    glutDisplayFunc(display);
    glutMouseFunc(handleMouse);
    glutTimerFunc(50, update, 0);
    sound();
    glutMainLoop();
    return 0;
}
