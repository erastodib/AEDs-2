public class HashRehashSimples {
    private Integer[] tabela;
    private int tamTab;

    public HashRehashSimples(int tamTab) {
        this.tamTab = tamTab;
        this.tabela = new Integer[tamTab];
    }

    private int hash1(int chave) {
        return Math.floorMod(chave, tamTab);
    }

    // Segunda função de hash (rehash)
    private int hash2(int chave) {
        return Math.floorMod(chave + 1, tamTab);
    }

    // Retorna o índice onde a chave está (p1 ou p2), ou -1 se não estiver na tabela
    private int buscarPosicao(int chave) {
        int p1 = hash1(chave);
        if (tabela[p1] != null && tabela[p1] == chave) {
            return p1;
        }

        int p2 = hash2(chave);
        if (tabela[p2] != null && tabela[p2] == chave) {
            return p2;
        }

        return -1;
    }

    public boolean inserir(int chave) {
        // Evita duplicatas
        if (buscarPosicao(chave) != -1) {
            System.out.println("Chave " + chave + " já existe (ignorado).");
            return false;
        }

        // 1ª tentativa: hash1
        int p1 = hash1(chave);
        if (tabela[p1] == null) {
            tabela[p1] = chave;
            System.out.println("Inserido " + chave + " via hash1 na posição " + p1);
            return true;
        }

        // 2ª tentativa: hash2 (rehash)
        int p2 = hash2(chave);
        if (tabela[p2] == null) {
            tabela[p2] = chave;
            System.out.println("Colisão em " + p1 + ": inserido " + chave + " via hash2 na posição " + p2);
            return true;
        }

        // Ambas posições já estão ocupadas
        System.out.println("Colisão em hash1 (" + p1 + ") e hash2 (" + p2 + "): não foi possível inserir " + chave);
        return false;
    }

    public boolean pesquisar(int chave) {
        int pos = buscarPosicao(chave);
        if (pos != -1) {
            System.out.println("Encontrado " + chave + " na posição " + pos);
            return true;
        }
        System.out.println("Chave " + chave + " não encontrada (-1).");
        return false;
    }

    public void imprimirTabela() {
        System.out.println("\n--- Estado da Tabela (Rehash) ---");
        for (int i = 0; i < tamTab; i++) {
            System.out.println("[" + i + "]: " + tabela[i]);
        }
    }

    public static void main(String[] args) {
        HashRehashSimples h = new HashRehashSimples(7);

        h.inserir(7);  // hash1(7) = 0 -> ocupa índice 0
        h.inserir(14); // hash1(14) = 0 (ocupado) -> hash2(14) = (14+1)%7 = 1 -> ocupa índice 1
        h.inserir(21); // hash1(21) = 0 (ocupado) -> hash2(21) = (21+1)%7 = 2 -> ocupa índice 2
        h.inserir(28); // hash1(28) = 0 (ocupado) -> hash2(28) = (28+1)%7 = 1 (ocupado) -> falha

        h.imprimirTabela();
        System.out.println();
        h.pesquisar(14);
        h.pesquisar(28);
    }
}
