// Généré par modele/augmenter_dataset.py (seed 20261211). Ne pas éditer à la main.
// Stats calculées sur les essais RÉELS d'Oscar (capteur brut, axes du capteur, non calibré).
// Entrée attendue : valeurs brutes int16 du MPU (±8 g, ±1000 °/s), ordre ax ay az gx gy gz.
#pragma once
#define IMU_FS_HZ 100
#define IMU_WIN 200
static const float IMU_LSB[6]       = {4096.000000f, 4096.000000f, 4096.000000f, 32.800000f, 32.800000f, 32.800000f};
static const float IMU_MU[6]        = {0.074394f, 0.092749f, 1.010710f, -10.358734f, -4.924501f, -0.219621f};
static const float IMU_INV_SIGMA[6] = {2.566368f, 3.431821f, 1.791728f, 0.012486f, 0.028667f, 0.017540f};
static inline float imu_norm(int16_t raw, int ch) {
    return ((float)raw / IMU_LSB[ch] - IMU_MU[ch]) * IMU_INV_SIGMA[ch];
}
