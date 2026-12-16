#include <ctype.h>
#include <errno.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MATERIAL_COUNT 8
#define WATER_SPECIFIC_HEAT 4186.0

extern const char *const MATERIALS[MATERIAL_COUNT];
extern const double SPECIFIC_HEAT[MATERIAL_COUNT];
extern const double DENSITY[MATERIAL_COUNT];
extern const double EXPANSION_COEFF[MATERIAL_COUNT];
extern const double CONDUCTIVITY[MATERIAL_COUNT];

#define MATERIAL_COUNT 8

const char *const MATERIALS[MATERIAL_COUNT] = {
    "Alüminyum", "Bakır", "Demir", "Gümüş",
    "Altın", "Kurşun", "Titanyum", "Cam"
};

const double SPECIFIC_HEAT[MATERIAL_COUNT] = {
    900.0, 385.0, 450.0, 235.0, 129.0, 128.0, 523.0, 840.0
};

const double DENSITY[MATERIAL_COUNT] = {
    2700.0, 8960.0, 7870.0, 10490.0,
    19300.0, 11340.0, 4510.0, 2500.0
};

const double EXPANSION_COEFF[MATERIAL_COUNT] = {
    23e-6, 17e-6, 12e-6, 19e-6,
    14e-6, 29e-6, 8.6e-6, 9e-6
};

const double CONDUCTIVITY[MATERIAL_COUNT] = {
    237.0, 401.0, 80.0, 429.0, 318.0, 35.0, 22.0, 1.0
};



/* Girdi fonksiyonları */
double read_number(const char *prompt);
int read_menu_choice(void);
void collect_inputs(int experiment, double *inputs);

/* Deney fonksiyonları */
void print_experiment_header(const char *engineer, const char *registration,
                             int number, const char *experiment_name);
void find_extremes(const double *results, int count, int *max_index, int *min_index);
int experiment_1(const char *const *materials, const double *specific_heat,
                 const double *density, const double *alpha, const double *conductivity,
                 const double *inputs, const char *engineer, const char *registration);
int experiment_2(const char *const *materials, const double *specific_heat,
                 const double *density, const double *alpha, const double *conductivity,
                 const double *inputs, const char *engineer, const char *registration);
int experiment_3(const char *const *materials, const double *specific_heat,
                 const double *density, const double *alpha, const double *conductivity,
                 const double *inputs, const char *engineer, const char *registration);
int experiment_4(const char *const *materials, const double *specific_heat,
                 const double *density, const double *alpha, const double *conductivity,
                 const double *inputs, const char *engineer, const char *registration);
int experiment_5(const char *const *materials, const double *specific_heat,
                 const double *density, const double *alpha, const double *conductivity,
                 const double *inputs, const char *engineer, const char *registration);
int experiment_6(const char *const *materials, const double *specific_heat,
                 const double *density, const double *alpha, const double *conductivity,
                 const double *inputs, const char *engineer, const char *registration);
int experiment_7(const char *const *materials, const double *specific_heat,
                 const double *density, const double *alpha, const double *conductivity,
                 const double *inputs, const char *engineer, const char *registration);
int experiment_8(const char *const *materials, const double *specific_heat,
                 const double *density, const double *alpha, const double *conductivity,
                 const double *inputs, const char *engineer, const char *registration);
int experiment_9(const char *const *materials, const double *specific_heat,
                 const double *density, const double *alpha, const double *conductivity,
                 const double *inputs, const char *engineer, const char *registration);

/* ---------------- GİRDİ İŞLEMLERİ ---------------- */

double read_number(const char *prompt)
{
    char line[160];
    char *end_pointer;
    double value;

    for (;;) {
        printf("%s", prompt);

        if (fgets(line, sizeof(line), stdin) == NULL) {
            printf("\nGirdi sonlandı. Lütfen programı yeniden başlatın.\n");
            exit(EXIT_FAILURE);
        }

        errno = 0;
        value = strtod(line, &end_pointer);

        if (end_pointer == line || errno == ERANGE) {
            printf("Geçersiz giriş. Lütfen sayısal bir değer girin.\n");
            continue;
        }

        while (*end_pointer != '\0' && isspace((unsigned char)*end_pointer)) {
            end_pointer++;
        }

        if (*end_pointer != '\0') {
            printf("Geçersiz giriş. Harf veya fazladan karakter kullanmayın.\n");
            continue;
        }

        return value;
    }
}

/* Menü seçimi*/
int read_menu_choice(void)
{
    double choice;

    for (;;) {
        choice = read_number("Bir deney seçin (1-9): ");

        if (choice >= 0.0 && choice <= 9.0 && choice == (int)choice) {
            return (int)choice;
        }

        printf("Geçersiz seçim. 0 ile 9 arasında bir tam sayı girin.\n");
    }
}


void collect_inputs(int experiment, double *inputs)
{
    switch (experiment) {
        case 1:
            *(inputs + 0) = read_number("Kütle (kg): ");
            *(inputs + 0) = *(inputs + 0) < 0.0 ? -(*(inputs + 0)) : *(inputs + 0);
            *(inputs + 1) = read_number("Sıcaklık değişimi, ΔT (°C): ");
            break;

        case 2:
            *(inputs + 0) = read_number("Verilen ısı, Q (J): ");
            for (;;) {
                *(inputs + 1) = read_number("Kütle (kg, 0'dan büyük olmalı): ");
                *(inputs + 1) = *(inputs + 1) < 0.0 ? -(*(inputs + 1)) : *(inputs + 1);
                if (*(inputs + 1) > 0.0) {
                    break;
                }
                printf("Bu hesaplama için kütle sıfır olamaz. Tekrar deneyin.\n");
            }
            break;

        case 3:
            *(inputs + 0) = read_number("Örnek hacmi (m³): ");
            *(inputs + 0) = *(inputs + 0) < 0.0 ? -(*(inputs + 0)) : *(inputs + 0);
            break;

        case 4:
            *(inputs + 0) = read_number("Örnek hacmi (m³): ");
            *(inputs + 0) = *(inputs + 0) < 0.0 ? -(*(inputs + 0)) : *(inputs + 0);
            break;

        case 5:
            *(inputs + 0) = read_number("İlk uzunluk, L₀ (m): ");
            *(inputs + 0) = *(inputs + 0) < 0.0 ? -(*(inputs + 0)) : *(inputs + 0);
            *(inputs + 1) = read_number("Sıcaklık değişimi, ΔT (°C): ");
            break;

        case 6:
            *(inputs + 0) = read_number("İlk hacim, V₀ (m³): ");
            *(inputs + 0) = *(inputs + 0) < 0.0 ? -(*(inputs + 0)) : *(inputs + 0);
            *(inputs + 1) = read_number("Sıcaklık değişimi, ΔT (°C): ");
            break;

        case 7:
            *(inputs + 0) = read_number("Plaka alanı, A (m²): ");
            *(inputs + 0) = *(inputs + 0) < 0.0 ? -(*(inputs + 0)) : *(inputs + 0);
            for (;;) {
                *(inputs + 1) = read_number("Plaka kalınlığı, d (m, 0'dan büyük olmalı): ");
                *(inputs + 1) = *(inputs + 1) < 0.0 ? -(*(inputs + 1)) : *(inputs + 1);
                if (*(inputs + 1) > 0.0) {
                    break;
                }
                printf("Kalınlık sıfır olamaz. Tekrar deneyin.\n");
            }
            *(inputs + 2) = read_number("Sıcak tarafın sıcaklığı, T₁ (°C): ");
            *(inputs + 3) = read_number("Soğuk tarafın sıcaklığı, T₂ (°C): ");
            break;

        case 8:
            *(inputs + 0) = read_number("Kütle (kg): ");
            *(inputs + 0) = *(inputs + 0) < 0.0 ? -(*(inputs + 0)) : *(inputs + 0);

            for (;;) {
                *(inputs + 1) = read_number("Sıcaklık artışı, ΔT (°C; negatif olamaz): ");
                if (*(inputs + 1) >= 0.0) {
                    break;
                }
                printf("Isıtıcı negatif sıcaklık artışı oluşturamaz. Tekrar deneyin.\n");
            }

            for (;;) {
                *(inputs + 2) = read_number("Isıtıcı gücü, P (W, 0'dan büyük olmalı): ");
                *(inputs + 2) = *(inputs + 2) < 0.0 ? -(*(inputs + 2)) : *(inputs + 2);
                if (*(inputs + 2) > 0.0) {
                    break;
                }
                printf("Güç sıfır olamaz. Tekrar deneyin.\n");
            }
            break;

        case 9:
            for (;;) {
                *(inputs + 0) = read_number("Malzeme kütlesi, m₁ (kg): ");
                *(inputs + 0) = *(inputs + 0) < 0.0 ? -(*(inputs + 0)) : *(inputs + 0);
                *(inputs + 2) = read_number("Su kütlesi, m₂ (kg): ");
                *(inputs + 2) = *(inputs + 2) < 0.0 ? -(*(inputs + 2)) : *(inputs + 2);

                if (*(inputs + 0) > 0.0 || *(inputs + 2) > 0.0) {
                    break;
                }
                printf("İki kütle de sıfır olamaz. Lütfen kütleleri yeniden girin.\n");
            }
            *(inputs + 1) = read_number("Malzemenin ilk sıcaklığı, T₁ (°C): ");
            *(inputs + 3) = read_number("Suyun ilk sıcaklığı, T₂ (°C): ");
            break;

        default:
            break;
    }
}

/* ---------------- DENEY HESAPLAMALARI ---------------- */
#define LINE_WIDTH 72

void print_experiment_header(const char *engineer, const char *registration,
                             int number, const char *experiment_name)
{
    printf("\n\n==================== EXPERIMENT RECORD ====================\n");
    printf("Mühendis       : %s\n", engineer);
    printf("Laboratuvar No.: %s\n", registration);
    printf("Deney           : %d - %s\n", number, experiment_name);
    printf("------------------------------------------------------------\n");
}

void find_extremes(const double *results, int count, int *max_index, int *min_index)
{
    int i;

    *max_index = 0;
    *min_index = 0;

    for (i = 1; i < count; i++) {
        /* Sıkı karşılaştırmalar, eşitlik durumunda küçük indeksi korur. */
        if (*(results + i) > *(results + *max_index)) {
            *max_index = i;
        }
        if (*(results + i) < *(results + *min_index)) {
            *min_index = i;
        }
    }
}

static int allocate_results(double **results)
{
    *results = (double *)malloc(MATERIAL_COUNT * sizeof(double));

    if (*results == NULL) {
        fprintf(stderr, "Bellek ayırma başarısız oldu. Deney tamamlanamadı.\n");
        return 0;
    }
    return 1;
}

static void print_extremes(const char *const *materials, const double *results,
                           const char *unit)
{
    int max_index;
    int min_index;

    find_extremes(results, MATERIAL_COUNT, &max_index, &min_index);

    printf("------------------------------------------------------------\n");
    printf("En yüksek sonuç: %s (%.2f %s)\n",
           *(materials + max_index), *(results + max_index), unit);
    printf("En düşük sonuç : %s (%.2f %s)\n",
           *(materials + min_index), *(results + min_index), unit);
}

static void print_results(const char *const *materials, const double *results,
                          const char *label, const char *unit)
{
    int i;

    for (i = 0; i < MATERIAL_COUNT; i++) {
        printf("%-12s : %-12s = %12.2f %s\n",
               *(materials + i), label, *(results + i), unit);
    }
}


int experiment_1(const char *const *materials, const double *specific_heat,
                 const double *density, const double *alpha, const double *conductivity,
                 const double *inputs, const char *engineer, const char *registration)
{
    int i;
    double *results;
    double mass = *(inputs + 0);
    double delta_t = *(inputs + 1);

    (void)density; (void)alpha; (void)conductivity;

    if (!allocate_results(&results)) return 0;

    print_experiment_header(engineer, registration, 1, "Isı Miktarı");
    printf("Girdiler: kütle = %.2f kg, ΔT = %.2f C\n", mass, delta_t);

    for (i = 0; i < MATERIAL_COUNT; i++) {
        *(results + i) = mass * (*(specific_heat + i)) * delta_t;
    }

    print_results(materials, results, "Q", "J");
    if (delta_t < 0.0) printf("Yorum: Malzeme ısı verdi.\n");
    else if (delta_t > 0.0) printf("Yorum: Malzeme ısı aldı.\n");
    else printf("Yorum: Sıcaklık değişimi olmadığından Q sıfırdır.\n");

    print_extremes(materials, results, "J");
    free(results);
    return 1;
}

int experiment_2(const char *const *materials, const double *specific_heat,
                 const double *density, const double *alpha, const double *conductivity,
                 const double *inputs, const char *engineer, const char *registration)
{
    int i;
    double *results;
    double heat = *(inputs + 0);
    double mass = *(inputs + 1);

    (void)density; (void)alpha; (void)conductivity;

    if (!allocate_results(&results)) return 0;

    print_experiment_header(engineer, registration, 2, "Sıcaklık Değişimi");
    printf("Girdiler: Q = %.2f J, kütle = %.2f kg\n", heat, mass);

    for (i = 0; i < MATERIAL_COUNT; i++) {
        *(results + i) = heat / (mass * (*(specific_heat + i)));
    }

    print_results(materials, results, "ΔT", "C");
    printf("Yorum: Negatif sonuç, malzemenin sıcaklığının azaldığı anlamına gelir.\n");
    print_extremes(materials, results, "C");
    free(results);
    return 1;
}

int experiment_3(const char *const *materials, const double *specific_heat,
                 const double *density, const double *alpha, const double *conductivity,
                 const double *inputs, const char *engineer, const char *registration)
{
    int i;
    double *results;
    double volume = *(inputs + 0);

    (void)specific_heat; (void)alpha; (void)conductivity;

    if (!allocate_results(&results)) return 0;

    print_experiment_header(engineer, registration, 3, "Kütle Hesaplama");
    printf("Girdi: hacim = %.2f m^3\n", volume);

    for (i = 0; i < MATERIAL_COUNT; i++) {
        *(results + i) = (*(density + i)) * volume;
    }

    print_results(materials, results, "kütle", "kg");
    printf("Yorum: Yoğunlukları farklı olduğu için eşit hacimli malzemelerin kütleleri farklıdır.\n");
    print_extremes(materials, results, "kg");
    free(results);
    return 1;
}

int experiment_4(const char *const *materials, const double *specific_heat,
                 const double *density, const double *alpha, const double *conductivity,
                 const double *inputs, const char *engineer, const char *registration)
{
    int i;
    double *results;
    double volume = *(inputs + 0);

    (void)alpha; (void)conductivity;

    if (!allocate_results(&results)) return 0;

    print_experiment_header(engineer, registration, 4, "Isı Sığası");
    printf("Girdi: hacim = %.2f m^3\n", volume);

    for (i = 0; i < MATERIAL_COUNT; i++) {
        double mass = (*(density + i)) * volume;
        *(results + i) = mass * (*(specific_heat + i));
    }

    print_results(materials, results, "C", "J/K");
    printf("Yorum: Isı sığası, örneğin sıcaklığını 1 K artırmak için gereken enerjidir.\n");
    print_extremes(materials, results, "J/K");
    free(results);
    return 1;
}

int experiment_5(const char *const *materials, const double *specific_heat,
                 const double *density, const double *alpha, const double *conductivity,
                 const double *inputs, const char *engineer, const char *registration)
{
    int i;
    double *results;
    double initial_length = *(inputs + 0);
    double delta_t = *(inputs + 1);

    (void)specific_heat; (void)density; (void)conductivity;

    if (!allocate_results(&results)) return 0;

    print_experiment_header(engineer, registration, 5, "Boyca Genleşme");
    printf("Girdiler: L0 = %.2f m, ΔT = %.2f C\n", initial_length, delta_t);

    for (i = 0; i < MATERIAL_COUNT; i++) {
        double delta_length_m = initial_length * (*(alpha + i)) * delta_t;
        *(results + i) = delta_length_m * 1000.0; /* ΔL değerini mm cinsinden sakla. */
    }

    for (i = 0; i < MATERIAL_COUNT; i++) {
        double final_length = initial_length + (*(results + i) / 1000.0);
        printf("%-12s : delta L = %10.2f mm | final L = %.6f m\n",
               *(materials + i), *(results + i), final_length);
    }

    printf("Yorum: Pozitif ΔL uzamayı, negatif değer ise büzülmeyi gösterir.\n");
    print_extremes(materials, results, "mm");
    free(results);
    return 1;
}

int experiment_6(const char *const *materials, const double *specific_heat,
                 const double *density, const double *alpha, const double *conductivity,
                 const double *inputs, const char *engineer, const char *registration)
{
    int i;
    double *results;
    double initial_volume = *(inputs + 0);
    double delta_t = *(inputs + 1);

    (void)specific_heat; (void)density; (void)conductivity;

    if (!allocate_results(&results)) return 0;

    print_experiment_header(engineer, registration, 6, "Hacimce Genleşme");
    printf("Girdiler: V0 = %.2f m^3, ΔT = %.2f C\n", initial_volume, delta_t);

    for (i = 0; i < MATERIAL_COUNT; i++) {
        double delta_volume_m3 = initial_volume * 3.0 * (*(alpha + i)) * delta_t;
        *(results + i) = delta_volume_m3 * 1000000.0; /* ΔV değerini cm³ cinsinden sakla. */
    }

    print_results(materials, results, "ΔV", "cm^3");
    printf("Yorum: Hacim genleşme katsayısı yaklaşık olarak alfa katsayısının 3 katı alınır.\n");
    print_extremes(materials, results, "cm^3");
    free(results);
    return 1;
}

int experiment_7(const char *const *materials, const double *specific_heat,
                 const double *density, const double *alpha, const double *conductivity,
                 const double *inputs, const char *engineer, const char *registration)
{
    int i;
    double *results;
    double area = *(inputs + 0);
    double thickness = *(inputs + 1);
    double hot_temp = *(inputs + 2);
    double cold_temp = *(inputs + 3);

    (void)specific_heat; (void)density; (void)alpha;

    if (!allocate_results(&results)) return 0;

    print_experiment_header(engineer, registration, 7, "Isı İletimi");
    printf("Girdiler: A = %.2f m^2, d = %.2f m, T1 = %.2f C, T2 = %.2f C\n",
           area, thickness, hot_temp, cold_temp);

    for (i = 0; i < MATERIAL_COUNT; i++) {
        *(results + i) = (*(conductivity + i)) * area * (hot_temp - cold_temp) / thickness;
    }

    print_results(materials, results, "P", "W");
    if (hot_temp > cold_temp) printf("Yorum: Isı 1. taraftan 2. tarafa akar.\n");
    else if (hot_temp < cold_temp) printf("Yorum: Isı 2. taraftan 1. tarafa akar; işaretli P değeri negatiftir.\n");
    else printf("Yorum: Sıcaklık farkı olmadığından hesaplanan ısı aktarım hızı sıfırdır.\n");

    print_extremes(materials, results, "W");
    free(results);
    return 1;
}

int experiment_8(const char *const *materials, const double *specific_heat,
                 const double *density, const double *alpha, const double *conductivity,
                 const double *inputs, const char *engineer, const char *registration)
{
    int i;
    double *results;
    double mass = *(inputs + 0);
    double delta_t = *(inputs + 1);
    double power = *(inputs + 2);

    (void)density; (void)alpha; (void)conductivity;

    if (!allocate_results(&results)) return 0;

    print_experiment_header(engineer, registration, 8, "Isıtma Süresi");
    printf("Girdiler: kütle = %.2f kg, ΔT = %.2f C, güç = %.2f W\n",
           mass, delta_t, power);

    for (i = 0; i < MATERIAL_COUNT; i++) {
        *(results + i) = mass * (*(specific_heat + i)) * delta_t / power;
    }

    for (i = 0; i < MATERIAL_COUNT; i++) {
        long total_seconds = (long)llround(*(results + i));
        long minutes = total_seconds / 60;
        long seconds = total_seconds % 60;
        printf("%-12s : time = %12.2f s | %ld:%02ld (min:sec)\n",
               *(materials + i), *(results + i), minutes, seconds);
    }

    printf("Yorum: Hesaplamada çevreye ısı kaybı olmadığı varsayılır.\n");
    print_extremes(materials, results, "s");
    free(results);
    return 1;
}

int experiment_9(const char *const *materials, const double *specific_heat,
                 const double *density, const double *alpha, const double *conductivity,
                 const double *inputs, const char *engineer, const char *registration)
{
    int i;
    double *results;
    double material_mass = *(inputs + 0);
    double material_temp = *(inputs + 1);
    double water_mass = *(inputs + 2);
    double water_temp = *(inputs + 3);

    (void)density; (void)alpha; (void)conductivity;

    if (!allocate_results(&results)) return 0;

    print_experiment_header(engineer, registration, 9, "Isıl Denge (Kalorimetre)");
    printf("Girdiler: m1 = %.2f kg, T1 = %.2f C, m2 = %.2f kg, T2 = %.2f C\n",
           material_mass, material_temp, water_mass, water_temp);

    for (i = 0; i < MATERIAL_COUNT; i++) {
        double numerator = material_mass * (*(specific_heat + i)) * material_temp
                         + water_mass * WATER_SPECIFIC_HEAT * water_temp;
        double denominator = material_mass * (*(specific_heat + i))
                           + water_mass * WATER_SPECIFIC_HEAT;
        *(results + i) = numerator / denominator;
    }

    print_results(materials, results, "Son sıcaklık", "C");
    if (material_temp > water_temp) {
        printf("Yorum: Malzeme ısı verdi, su ise ısı aldı.\n");
    } else if (material_temp < water_temp) {
        printf("Yorum: Su ısı verdi, malzeme ise ısı aldı.\n");
    } else {
        printf("Yorum: İlk sıcaklıklar eşit olduğundan ısı alışverişi gerçekleşmez.\n");
    }

    print_extremes(materials, results, "C");
    free(results);
    return 1;
}

/* ---------------- ANA PROGRAM ---------------- */


static void print_menu(void)
{
    printf("\n================ ISIL DENEYLER LABORATUVARI ================\n");
    printf(" 1. Isı Miktarı\n");
    printf(" 2. Sıcaklık Değişimi\n");
    printf(" 3. Kütle Hesaplama\n");
    printf(" 4. Isı Sığası\n");
    printf(" 5. Boyca Genleşme\n");
    printf(" 6. Hacimce Genleşme\n");
    printf(" 7. Isı İletimi\n");
    printf(" 8. Isıtma Süresi\n");
    printf(" 9. Isıl Denge (Kalorimetre)\n");
    printf(" 0. Çıkış yap ve oturum özetini göster\n");
    printf("==========================================================\n");
}

static void read_text(const char *prompt, char *destination, size_t capacity)
{
    size_t length;

    for (;;) {
        printf("%s", prompt);
        if (fgets(destination, (int)capacity, stdin) == NULL) {
            printf("\nGirdi sonlandı. Lütfen programı yeniden başlatın.\n");
            exit(EXIT_FAILURE);
        }

        length = strlen(destination);
        if (length > 0 && *(destination + length - 1) == '\n') {
            *(destination + length - 1) = '\0';
        } else {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) { }
        }

        if (*destination != '\0') {
            return;
        }
        printf("Bu alan boş bırakılamaz.\n");
    }
}

int main(void)
{
    char engineer[100];
    char registration[40];
    double inputs[4] = {0.0, 0.0, 0.0, 0.0};
    int choice;
    int completed_experiments = 0;
    int completed;

    printf("==========================================================\n");
    printf("             ISIL DENEYLER LABORATUVARI SİMÜLATÖRÜ          \n");
    printf("==========================================================\n");

    read_text("Mühendisin adı: ", engineer, sizeof(engineer));
    read_text("Laboratuvar kayıt numarası: ", registration, sizeof(registration));

    for (;;) {
        print_menu();
        choice = read_menu_choice();

        if (choice == 0) {
            printf("\n================ OTURUM ÖZETİ ===========================\n");
            printf("Mühendis                 : %s\n", engineer);
            printf("Laboratuvar kaydı        : %s\n", registration);
            printf("Tamamlanan deney sayısı : %d\n", completed_experiments);
            printf("Oturum sona erdi. Teşekkürler.\n");
            break;
        }

        collect_inputs(choice, inputs);
        completed = 0;

        switch (choice) {
            case 1:
                completed = experiment_1(MATERIALS, SPECIFIC_HEAT, DENSITY,
                    EXPANSION_COEFF, CONDUCTIVITY, inputs, engineer, registration);
                break;
            case 2:
                completed = experiment_2(MATERIALS, SPECIFIC_HEAT, DENSITY,
                    EXPANSION_COEFF, CONDUCTIVITY, inputs, engineer, registration);
                break;
            case 3:
                completed = experiment_3(MATERIALS, SPECIFIC_HEAT, DENSITY,
                    EXPANSION_COEFF, CONDUCTIVITY, inputs, engineer, registration);
                break;
            case 4:
                completed = experiment_4(MATERIALS, SPECIFIC_HEAT, DENSITY,
                    EXPANSION_COEFF, CONDUCTIVITY, inputs, engineer, registration);
                break;
            case 5:
                completed = experiment_5(MATERIALS, SPECIFIC_HEAT, DENSITY,
                    EXPANSION_COEFF, CONDUCTIVITY, inputs, engineer, registration);
                break;
            case 6:
                completed = experiment_6(MATERIALS, SPECIFIC_HEAT, DENSITY,
                    EXPANSION_COEFF, CONDUCTIVITY, inputs, engineer, registration);
                break;
            case 7:
                completed = experiment_7(MATERIALS, SPECIFIC_HEAT, DENSITY,
                    EXPANSION_COEFF, CONDUCTIVITY, inputs, engineer, registration);
                break;
            case 8:
                completed = experiment_8(MATERIALS, SPECIFIC_HEAT, DENSITY,
                    EXPANSION_COEFF, CONDUCTIVITY, inputs, engineer, registration);
                break;
            case 9:
                completed = experiment_9(MATERIALS, SPECIFIC_HEAT, DENSITY,
                    EXPANSION_COEFF, CONDUCTIVITY, inputs, engineer, registration);
                break;
            default:
                /* Normal kullanımda read_menu_choice() bu dala girilmesini engeller. */
                printf("Geçersiz seçim.\n");
                break;
        }

        if (completed) {
            completed_experiments++;
        }
        printf("\nMenüye dönmek için Enter tuşuna basın...");
        {
            char pause_line[8];
            (void)fgets(pause_line, sizeof(pause_line), stdin);
        }
    }

    return 0;
}
