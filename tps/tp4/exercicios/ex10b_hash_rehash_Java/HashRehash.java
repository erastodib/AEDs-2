import java.io.File;
import java.io.FileNotFoundException;
import java.util.Scanner;

public class HashRehash {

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

    private Veiculo[] tabela;
    private int tamTab;

    public HashRehash() {
        this.tamTab = 83;
        this.tabela = new Veiculo[tamTab];
    }

    private int asciiModelo(String modelo) {
        int soma = 0;
        for (int i = 0; i < modelo.length(); i++) {
            soma += (int) modelo.charAt(i);
        }
        return soma;
    }

    private int hash1(String modelo) {
        return asciiModelo(modelo) % tamTab;
    }

    private int hash2(String modelo) {
        return (asciiModelo(modelo) + 1) % tamTab;
    }

    private int buscarPosicao(String modelo) {
        int p1 = hash1(modelo);
        if (tabela[p1] != null && tabela[p1].getModelo().equals(modelo)) {
            return p1;
        }

        int p2 = hash2(modelo);
        if (tabela[p2] != null && tabela[p2].getModelo().equals(modelo)) {
            return p2;
        }

        return -1;
    }

    public boolean inserir(Veiculo x) {
        if (x == null || x.getModelo() == null) return false;
        if (buscarPosicao(x.getModelo()) != -1) return false;

        int p1 = hash1(x.getModelo());
        if (tabela[p1] == null) {
            tabela[p1] = x;
            return true;
        }

        int p2 = hash2(x.getModelo());
        if (tabela[p2] == null) {
            tabela[p2] = x;
            return true;
        }

        System.out.println(x.getModelo());
        return false;
    }

    public boolean pesquisar(String modelo) {
        int pos = buscarPosicao(modelo);
        if (pos != -1) {
            System.out.println(pos + " " + tabela[pos].format());
            return true;
        } else {
            System.out.println("-1");
            return false;
        }
    }

    // ---------------------------------------------------------------------------------------
    // MAIN

    public static void main(String[] args) {

        LeitorCSV leitor = new LeitorCSV();
        Veiculo[] veiculos = leitor.lerCSV("/tmp/veiculos.csv");

        HashRehash hash = new HashRehash();

        Scanner scanner = new Scanner(System.in);

        int id;
        while (scanner.hasNextInt() && (id = scanner.nextInt()) != -1) {
            for (int i = 0; i < veiculos.length; i++) {
                if (veiculos[i] != null && veiculos[i].getId() == id) {
                    hash.inserir(veiculos[i]);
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
            hash.pesquisar(modelo);
        }

        scanner.close();
    }
}
