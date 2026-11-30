import java.io.File;
import java.io.FileNotFoundException;
import java.util.Scanner;

public class Bicolor {

    private static class Data {
        private int ano;
        private int mes;
        private int dia;

        public void parseData(String dataStr) {
            if (dataStr != null && !dataStr.isEmpty()) {
                String[] partes = dataStr.trim().split("-");

                if (partes.length == 3) {
                    this.ano = Integer.parseInt(partes[0].trim());
                    this.mes = Integer.parseInt(partes[1].trim());
                    this.dia = Integer.parseInt(partes[2].trim());
                }
            }
        }

        public String format() {
            return String.format("%02d/%02d/%04d", dia, mes, ano);
        }
    }

    private static class Veiculo {
        private int id;
        private String marca;
        private String modelo;
        private int ano;
        private String categoria;
        private String combustivel;
        private int cilindros;
        private float cilindrada;
        private String transmissao;
        private String tracao;
        private float consumoCidade;
        private float consumoEstrada;
        private float co2;
        private boolean turbo;
        private Data dataRegistro;

        public int getId() { return this.id; }
        public String getModelo() { return this.modelo; }

        public void parseVeiculo(String strVeiculo) {
            int i = 0;
            String[] veiculo = strVeiculo.split(",");

            this.id = Integer.parseInt(veiculo[i++].trim());
            this.marca = veiculo[i++].trim();
            this.modelo = veiculo[i++].trim();
            this.ano = Integer.parseInt(veiculo[i++].trim());
            this.categoria = veiculo[i++].trim();
            this.combustivel = veiculo[i++].trim();
            this.cilindros = Integer.parseInt(veiculo[i++].trim());
            this.cilindrada = Float.parseFloat(veiculo[i++].trim());
            this.transmissao = veiculo[i++].trim();
            this.tracao = veiculo[i++].trim();
            this.consumoCidade = Float.parseFloat(veiculo[i++].trim());
            this.consumoEstrada = Float.parseFloat(veiculo[i++].trim());
            this.co2 = Float.parseFloat(veiculo[i++].trim());
            this.turbo = Boolean.parseBoolean(veiculo[i++].trim());

            this.dataRegistro = new Data();
            this.dataRegistro.parseData(veiculo[i]);
        }

        public String format() {
            return String.format(
                "[%d ## %s ## %s ## %d ## %s ## [%s] ## %d ## %.1f ## %s ## %s ## %.2f ## %.2f ## %.1f ## %b ## %s]",
                id,
                marca,
                modelo,
                ano,
                categoria,
                combustivel.replace(";", ","),
                cilindros,
                cilindrada,
                transmissao,
                tracao,
                consumoCidade,
                consumoEstrada,
                co2,
                turbo,
                dataRegistro.format()
            );
        }
    }

    private static class LeitorCSV {
        Veiculo[] lerCSV(String path) {
            Veiculo[] array = new Veiculo[512];
            int i = 0;

            try {
                Scanner file = new Scanner(new File(path));

                if (file.hasNextLine()) {
                    file.nextLine();
                }

                while (file.hasNextLine()) {
                    String linha = file.nextLine();
                    if (!linha.trim().isEmpty()) {
                        Veiculo v = new Veiculo();
                        v.parseVeiculo(linha);
                        if (i == array.length) {
                            Veiculo[] novo = new Veiculo[array.length * 2];
                            System.arraycopy(array, 0, novo, 0, array.length);
                            array = novo;
                        }
                        array[i++] = v;
                    }
                }

                file.close();
                return array;
            } catch (FileNotFoundException e) {
                throw new RuntimeException(e);
            }
        }
    }

    // NODE
    private static class No {
        private Veiculo veiculo;
        private boolean cor; // true = RED, false = BLACK
        private No esq, dir;

        public No(Veiculo veiculo) {
            this(veiculo, false, null, null);
        }

        public No(Veiculo veiculo, boolean cor, No esq, No dir) {
            this.veiculo = veiculo;
            this.cor = cor;
            this.esq = esq;
            this.dir = dir;
        }
    }

    private No raiz;

    public Bicolor() {
        this.raiz = null;
    }

    private boolean ehVermelho(No n) {
        return n != null && n.cor;
    }

    // INSERT (empty)
    public void inserir(Veiculo x) {
        if (raiz == null) {
            raiz = new No(x, false, null, null);
        } else {
            inserir(x, null, null, null, raiz);
        }

        raiz.cor = false;
    }

    // INSERT (recursive)
    private void inserir(Veiculo x, No bisavo, No avo, No pai, No n) {
        if (n == null) {
            No criado = new No(x, true, null, null);
            if (x.getModelo().compareTo(pai.veiculo.getModelo()) < 0) {
                pai.esq = criado;
            } else {
                pai.dir = criado;
            }

            if (pai.cor) {
                balancear(bisavo, avo, pai, criado);
            }
        } else {
            if (eh4No(n)) {
                fragmentar(n);
                if (n == raiz) {
                    n.cor = false;
                } else if (pai != null && pai.cor) {
                    balancear(bisavo, avo, pai, n);
                }
            }

            int comp = x.getModelo().compareTo(n.veiculo.getModelo());
            if (comp < 0) {
                inserir(x, avo, pai, n, n.esq);
            } else if (comp > 0) {
                inserir(x, avo, pai, n, n.dir);
            }
            // Ignora duplicatas
        }
    }

    // BALANCE
    private void balancear(No bisavo, No avo, No pai, No n) {
        if (avo == null || pai == null || !pai.cor) {
            return;
        }

        No subarvore;
        if (pai.veiculo.getModelo().compareTo(avo.veiculo.getModelo()) > 0) {
            if (n.veiculo.getModelo().compareTo(pai.veiculo.getModelo()) > 0) {
                subarvore = rotacionarEsq(avo);
            } else {
                subarvore = rotacionarDirEsq(avo);
            }
        } else {
            if (n.veiculo.getModelo().compareTo(pai.veiculo.getModelo()) < 0) {
                subarvore = rotacionarDir(avo);
            } else {
                subarvore = rotacionarEsqDir(avo);
            }
        }

        if (bisavo == null) {
            raiz = subarvore;
        } else if (subarvore.veiculo.getModelo().compareTo(bisavo.veiculo.getModelo()) < 0) {
            bisavo.esq = subarvore;
        } else {
            bisavo.dir = subarvore;
        }

        subarvore.cor = false;
        if (subarvore.esq != null) {
            subarvore.esq.cor = true;
        }
        if (subarvore.dir != null) {
            subarvore.dir.cor = true;
        }
    }

    // ROTATIONS
    private No rotacionarEsq(No n) {
        No filho = n.dir;
        n.dir = filho.esq;
        filho.esq = n;
        return filho;
    }

    private No rotacionarDir(No n) {
        No filho = n.esq;
        n.esq = filho.dir;
        filho.dir = n;
        return filho;
    }

    private No rotacionarDirEsq(No n) {
        n.dir = rotacionarDir(n.dir);
        return rotacionarEsq(n);
    }

    private No rotacionarEsqDir(No n) {
        n.esq = rotacionarEsq(n.esq);
        return rotacionarDir(n);
    }

    private boolean eh4No(No n) {
        return n != null && n.esq != null && n.dir != null && n.esq.cor && n.dir.cor;
    }

    private void fragmentar(No n) {
        if (n == null || n.esq == null || n.dir == null) {
            return;
        }
        n.cor = true;
        n.esq.cor = false;
        n.dir.cor = false;
    }

    // SEARCH
    public boolean pesquisar(String modelo) {
        System.out.print("raiz");
        No n = raiz;

        while (n != null) {
            int comp = modelo.compareTo(n.veiculo.getModelo());
            if (comp == 0) {
                System.out.println(" SIM");
                return true;
            } else if (comp < 0) {
                System.out.print(" esq");
                n = n.esq;
            } else {
                System.out.print(" dir");
                n = n.dir;
            }
        }

        System.out.println(" NAO");
        return false;
    }

    // IN-ORDER
    public void emOrdem() {
        emOrdem(raiz);
    }

    private void emOrdem(No n) {
        if (n != null) {
            emOrdem(n.esq);
            System.out.println(n.veiculo.format());
            emOrdem(n.dir);
        }
    }

    public static void main(String[] args) {
        LeitorCSV leitor = new LeitorCSV();
        Veiculo[] veiculos = leitor.lerCSV("/tmp/veiculos.csv");

        Bicolor arvore = new Bicolor();
        Scanner scanner = new Scanner(System.in);

        int id;
        while (scanner.hasNextInt() && (id = scanner.nextInt()) != -1) {
            for (int i = 0; i < veiculos.length; i++) {
                if (veiculos[i] != null && veiculos[i].getId() == id) {
                    arvore.inserir(veiculos[i]);
                    break;
                }
            }
        }

        if (scanner.hasNextLine()) {
            scanner.nextLine();
        }

        while (scanner.hasNextLine()) {
            String modelo = scanner.nextLine();
            if (modelo.equals("FIM")) {
                break;
            }
            arvore.pesquisar(modelo);
        }

        arvore.emOrdem();
        scanner.close();
    }
}
