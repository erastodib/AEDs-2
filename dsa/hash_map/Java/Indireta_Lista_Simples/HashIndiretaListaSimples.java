public class HashIndiretaListaSimples {

    private static class Celula {
        int valor;
        Celula prox;

        Celula(int valor) {
            this.valor = valor;
            this.prox = null;
        }
    }

    private Celula[] tabela;
    private int tamTab;

    public HashIndiretaListaSimples(int tamTab) {
        this.tamTab = tamTab;
        this.tabela = new Celula[tamTab]; // Inicia tudo com null (listas vazias)
    }

    private int hash(int chave) {
        return Math.floorMod(chave, tamTab);
    }

    public boolean inserir(int chave) {
        int pos = hash(chave);
        Celula atual = tabela[pos];

        // Percorre a lista da posição para evitar chave duplicada
        while (atual != null) {
            if (atual.valor == chave) {
                System.out.println("Chave " + chave + " já existe na lista da posição " + pos + " (ignorado).");
                return false;
            }
            atual = atual.prox;
        }

        Celula nova = new Celula(chave);

        // Se a lista está vazia, vira o primeiro elemento; senão, vai ao final
        if (tabela[pos] == null) {
            tabela[pos] = nova;
        } else {
            atual = tabela[pos];
            while (atual.prox != null) {
                atual = atual.prox;
            }
            atual.prox = nova;
        }

        System.out.println("Inserido " + chave + " na lista da posição " + pos);
        return true;
    }

    public boolean pesquisar(int chave) {
        int pos = hash(chave);
        Celula atual = tabela[pos];

        while (atual != null) {
            if (atual.valor == chave) {
                System.out.println("Encontrado " + chave + " na lista da posição " + pos);
                return true;
            }
            atual = atual.prox;
        }

        System.out.println("Chave " + chave + " não encontrada (-1).");
        return false;
    }

    public void imprimirTabela() {
        System.out.println("\n--- Estado da Tabela (Hash Indireta com Lista) ---");
        for (int i = 0; i < tamTab; i++) {
            System.out.print("[" + i + "]: ");
            Celula atual = tabela[i];
            if (atual == null) {
                System.out.println("vazia");
            } else {
                while (atual != null) {
                    System.out.print(atual.valor + " -> ");
                    atual = atual.prox;
                }
                System.out.println("null");
            }
        }
    }

    public static void main(String[] args) {
        HashIndiretaListaSimples h = new HashIndiretaListaSimples(5);

        h.inserir(10); // 10 % 5 = 0
        h.inserir(15); // 15 % 5 = 0 -> vai para a mesma lista do 10
        h.inserir(20); // 20 % 5 = 0 -> vai para o final da lista do 10
        h.inserir(7);  // 7 % 5 = 2
        h.inserir(12); // 12 % 5 = 2 -> vai para a lista do 2

        h.imprimirTabela();
        System.out.println();
        h.pesquisar(20);
        h.pesquisar(8);
    }
}
