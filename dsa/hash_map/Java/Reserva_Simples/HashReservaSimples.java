public class HashReservaSimples {
    private Integer[] tabela;
    private int tamTab;
    private int tamReserva;
    private int numReserva;

    public HashReservaSimples(int tamTab, int tamReserva) {
        this.tamTab = tamTab;
        this.tamReserva = tamReserva;
        // Vetor único: [0 .. tamTab - 1] = área principal; [tamTab .. tamTab + tamReserva - 1] = reserva
        this.tabela = new Integer[tamTab + tamReserva];
        this.numReserva = 0;
    }

    // Função hash básica para inteiros (usando Math.floorMod para evitar índice negativo)
    private int hash(int chave) {
        return Math.floorMod(chave, tamTab);
    }

    // Procura onde a chave está; retorna o índice ou -1 se não existir
    private int buscarPosicao(int chave) {
        int pos = hash(chave);

        // 1) Verifica na posição principal
        if (tabela[pos] != null && tabela[pos] == chave) {
            return pos;
        }

        // 2) Se não estava lá, procura na área de reserva já preenchida
        for (int i = 0; i < numReserva; i++) {
            int posReserva = tamTab + i;
            if (tabela[posReserva] != null && tabela[posReserva] == chave) {
                return posReserva;
            }
        }

        return -1;
    }

    public boolean inserir(int chave) {
        // Evita duplicatas
        if (buscarPosicao(chave) != -1) {
            System.out.println("Chave " + chave + " já existe (ignorado).");
            return false;
        }

        int pos = hash(chave);

        // Caso 1: posição principal livre
        if (tabela[pos] == null) {
            tabela[pos] = chave;
            System.out.println("Inserido " + chave + " na posição principal " + pos);
            return true;
        }

        // Caso 2: colisão -> tenta inserir na área de reserva
        if (numReserva < tamReserva) {
            int posReserva = tamTab + numReserva;
            tabela[posReserva] = chave;
            numReserva++;
            System.out.println("Colisão em " + pos + ": inserido " + chave + " na reserva (índice " + posReserva + ")");
            return true;
        }

        // Caso 3: reserva cheia
        System.out.println("Sem espaço para inserir " + chave + " (área de reserva cheia).");
        return false;
    }

    public boolean pesquisar(int chave) {
        int pos = buscarPosicao(chave);
        if (pos != -1) {
            System.out.println("Encontrado " + chave + " no índice " + pos);
            return true;
        }
        System.out.println("Chave " + chave + " não encontrada (-1).");
        return false;
    }

    public void imprimirTabela() {
        System.out.println("\n--- Estado da Tabela (Principal + Reserva) ---");
        for (int i = 0; i < tabela.length; i++) {
            String area = (i < tamTab) ? "Principal" : "Reserva  ";
            System.out.println("[" + i + "] (" + area + "): " + tabela[i]);
        }
    }

    public static void main(String[] args) {
        // Área principal de tamanho 7 e reserva de tamanho 3
        HashReservaSimples h = new HashReservaSimples(7, 3);

        h.inserir(10); // 10 % 7 = 3 (principal)
        h.inserir(17); // 17 % 7 = 3 -> colisão -> reserva (índice 7)
        h.inserir(24); // 24 % 7 = 3 -> colisão -> reserva (índice 8)
        h.inserir(5);  // 5 % 7 = 5  (principal)
        h.inserir(31); // 31 % 7 = 3 -> colisão -> reserva (índice 9)
        h.inserir(38); // 38 % 7 = 3 -> colisão -> reserva cheia!

        h.imprimirTabela();
        System.out.println();
        h.pesquisar(24);
        h.pesquisar(99);
    }
}
