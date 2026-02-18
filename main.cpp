#include <iostream>
#include <cstdint>

using namespace std;

// Imprime um IP de 32 bits no formato A.B.C.D
void imprimirIP(uint32_t ip) {
    // Isola cada octeto usando Shift Right (>>) e AND Bitwise (&) com 0xFF
    cout << ((ip >> 24) & 0xFF) << "."
         << ((ip >> 16) & 0xFF) << "."
         << ((ip >> 8) & 0xFF) << "."
         << (ip & 0xFF);
}

void calcularRede() {
    uint32_t o1, o2, o3, o4;
    char ponto;
    int cidr;

    cout << "\nDigite o IP IPv4 (ex: 192.168.1.10): ";
    cin >> o1 >> ponto >> o2 >> ponto >> o3 >> ponto >> o4;

    cout << "Digite o CIDR (0 a 32, ex: 24): ";
    cin >> cidr;

    // Validacao dos limites de octetos e CIDR
    if (o1 > 255 || o2 > 255 || o3 > 255 || o4 > 255 || cidr < 0 || cidr > 32) {
        cout << "[ERRO] Valores invalidos! Os octetos devem ir de 0 a 255 e o CIDR de 0 a 32.\n";
        return;
    }

    // Empacota os 4 octetos em um unico inteiro de 32 bits usando Left Shift (<<) e OR (|)
    uint32_t ip_int = (o1 << 24) | (o2 << 16) | (o3 << 8) | o4;

    // Calcula a mascara de subrede baseada no CIDR
    uint32_t mascara = (cidr == 0) ? 0 : (0xFFFFFFFF << (32 - cidr));

    // Calcula o IP da rede usando Bitwise AND (&)
    uint32_t rede = ip_int & mascara;

    // Calcula o IP de broadcast usando Bitwise OR (|) e o complemento da mascara (~)
    uint32_t broadcast = rede | (~mascara);

    // Calcula a quantidade de hosts utilizaveis
    uint32_t hosts_utilizaveis = 0;
    if (cidr == 32) {
        hosts_utilizaveis = 0; 
    } else if (cidr == 31) {
        hosts_utilizaveis = 2; // RFC 3021: Links Ponto-a-Ponto
    } else {
        // Utiliza 1ULL para evitar overflow no deslocamento de bits
        hosts_utilizaveis = (1ULL << (32 - cidr)) - 2; 
    }

    // Exibicao dos resultados
    cout << "\n================ RESULTADOS ================" << endl;
    cout << "IP Inserido       : "; imprimirIP(ip_int); cout << " /" << cidr << endl;
    cout << "Mascara de Subrede: "; imprimirIP(mascara); cout << endl;
    cout << "IP da Rede        : "; imprimirIP(rede); cout << endl;
    
    if (cidr < 31) {
        cout << "Primeiro IP Util  : "; imprimirIP(rede + 1); cout << endl;
        cout << "Ultimo IP Util    : "; imprimirIP(broadcast - 1); cout << endl;
    }
    
    cout << "IP de Broadcast   : "; imprimirIP(broadcast); cout << endl;
    cout << "Hosts Utilizaveis : " << hosts_utilizaveis << endl;
    cout << "============================================" << endl;
}

int main() {
    cout << "********************************" << endl;
    cout << "  Calculadora de Subredes IPv4  " << endl;
    cout << "********************************" << endl;

    char continuar;
    
    // Loop principal da aplicacao
    do {
        calcularRede();
        
        cout << "\nDeseja realizar outro calculo? (S/N): ";
        cin >> continuar;
        
    } while (continuar == 'S' || continuar == 's');

    cout << "\nEncerrando o programa. Ate mais!" << endl;
    return 0;
}
