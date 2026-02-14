#include <stdio.h>
#include <windows.h>

void mostrarInfoMemoria() {
    MEMORYSTATUSEX memInfo;
    memInfo.dwLength = sizeof(MEMORYSTATUSEX);

    if (GlobalMemoryStatusEx(&memInfo)) {
        printf("=== INFORMACIÓN DE MEMORIA ===\n");
        printf("Memoria física total:      %.2f GB\n", 
               memInfo.ullTotalPhys / (1024.0 * 1024.0 * 1024.0));
        printf("Memoria física disponible: %.2f GB\n", 
               memInfo.ullAvailPhys / (1024.0 * 1024.0 * 1024.0));
        printf("Memoria en uso:            %lu%%\n", memInfo.dwMemoryLoad);
        printf("Memoria virtual total:     %.2f GB\n", 
               memInfo.ullTotalVirtual / (1024.0 * 1024.0 * 1024.0));
        printf("Memoria virtual disponible: %.2f GB\n\n", 
               memInfo.ullAvailVirtual / (1024.0 * 1024.0 * 1024.0));
    }
}

void mostrarInfoProcesador() {
    SYSTEM_INFO sysInfo;
    GetSystemInfo(&sysInfo);
    
    printf("=== INFORMACIÓN DEL PROCESADOR ===\n");
    printf("Número de procesadores: %lu\n", sysInfo.dwNumberOfProcessors);
    
    // Arquitectura
    printf("Arquitectura: ");
    switch (sysInfo.wProcessorArchitecture) {
        case PROCESSOR_ARCHITECTURE_AMD64:
            printf("x64 (AMD64)\n");
            break;
        case PROCESSOR_ARCHITECTURE_ARM:
            printf("ARM\n");
            break;
        case PROCESSOR_ARCHITECTURE_ARM64:
            printf("ARM64\n");
            break;
        case PROCESSOR_ARCHITECTURE_INTEL:
            printf("x86 (Intel)\n");
            break;
        default:
            printf("Desconocida\n");
    }
    
    printf("Nivel de procesador: %u\n", sysInfo.wProcessorLevel);
    printf("Revisión de procesador: %u\n", sysInfo.wProcessorRevision);
    printf("Tamaño de página: %lu bytes\n\n", sysInfo.dwPageSize);
}

void mostrarInfoSistema() {
    printf("=== INFORMACIÓN DEL SISTEMA OPERATIVO ===\n");
    
    // Nombre del equipo
    char nombreEquipo[256];
    DWORD tamano = sizeof(nombreEquipo);
    if (GetComputerNameA(nombreEquipo, &tamano)) {
        printf("Nombre del equipo: %s\n", nombreEquipo);
    }
    
    // Versión de Windows
    OSVERSIONINFOEXA osvi;
    ZeroMemory(&osvi, sizeof(OSVERSIONINFOEXA));
    osvi.dwOSVersionInfoSize = sizeof(OSVERSIONINFOEXA);
    
    printf("Sistema Operativo: Windows\n");
    
    // Tiempo de actividad del sistema
    ULONGLONG tiempoEncendido = GetTickCount64();
    unsigned long long segundos = tiempoEncendido / 1000;
    unsigned long long minutos = segundos / 60;
    unsigned long long horas = minutos / 60;
    unsigned long long dias = horas / 24;
    
    printf("Tiempo encendido: %llu días, %llu horas, %llu minutos\n\n", 
           dias, horas % 24, minutos % 60);
}

void mostrarInfoDisco() {
    printf("=== INFORMACIÓN DE DISCO (C:) ===\n");
    
    ULARGE_INTEGER espacioLibre, espacioTotal, espacioDisponible;
    
    if (GetDiskFreeSpaceExA("C:\\", &espacioDisponible, &espacioTotal, &espacioLibre)) {
        printf("Espacio total:      %.2f GB\n", 
               espacioTotal.QuadPart / (1024.0 * 1024.0 * 1024.0));
        printf("Espacio disponible: %.2f GB\n", 
               espacioLibre.QuadPart / (1024.0 * 1024.0 * 1024.0));
        printf("Espacio usado:      %.2f GB\n\n", 
               (espacioTotal.QuadPart - espacioLibre.QuadPart) / (1024.0 * 1024.0 * 1024.0));
    }
}

int main() {
    // Configurar consola para UTF-8
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    printf("====================================\n");
    printf("  INFORMACIÓN DEL SISTEMA\n");
    printf("====================================\n\n");
    
    mostrarInfoSistema();
    mostrarInfoMemoria();
    mostrarInfoProcesador();
    mostrarInfoDisco();
    
    printf("Presiona Enter para salir...");
    getchar();
    
    return 0;
}