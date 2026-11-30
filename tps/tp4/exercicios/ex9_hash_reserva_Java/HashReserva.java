import java.io.File;
import java.io.FileNotFoundException;
import java.util.Scanner;

public class HashReserva {

	private static class Data {
		private int ano;
		private int mes;
		private int dia;

		public void parseData(String dataStr) {
			if (dataStr != null && !dataStr.isEmpty()) {
				String[] partes = dataStr.split("-");

				if (partes.length == 3) {
					this.ano = Integer.parseInt(partes[0]);
					this.mes = Integer.parseInt(partes[1]);
					this.dia = Integer.parseInt(partes[2]);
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

		// GETTERS
		public int getId() { return this.id; }
		public String getMarca() { return this.marca; }
		public String getModelo() { return this.modelo; }
		public int getAno() { return this.ano; }
		public String getCategoria() { return this.categoria; }
		public String getCombustivel() { return this.combustivel; }
		public int getCilindros() { return this.cilindros; }
		public float getCilindrada() { return this.cilindrada; }
		public String getTransmissao() { return this.transmissao; }
		public String getTracao() { return this.tracao; }
		public float getConsumoCidade() { return this.consumoCidade; }
		public float getConsumoEstrada() { return this.consumoEstrada; }
		public float getCo2() { return this.co2; }
		public boolean getTurbo() { return this.turbo; }
		public Data getDataRegistro() { return this.dataRegistro; }

		public void parseVeiculo(String strVeiculo) {
			int i = 0;

			String[] veiculo = strVeiculo.split(",");

			this.id = Integer.parseInt(veiculo[i++]);
			this.marca = veiculo[i++];
			this.modelo = veiculo[i++];
			this.ano = Integer.parseInt(veiculo[i++]);
			this.categoria = veiculo[i++];
			this.combustivel = veiculo[i++];
			this.cilindros = Integer.parseInt(veiculo[i++]);
			this.cilindrada = Float.parseFloat(veiculo[i++]);
			this.transmissao = veiculo[i++];
			this.tracao = veiculo[i++];
			this.consumoCidade = Float.parseFloat(veiculo[i++]);
			this.consumoEstrada = Float.parseFloat(veiculo[i++]);
			this.co2 = Float.parseFloat(veiculo[i++]);
			this.turbo = Boolean.parseBoolean(veiculo[i++]);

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

				file.nextLine();

				while (file.hasNextLine()) {
					String linha = file.nextLine();
					Veiculo v = new Veiculo();
					v.parseVeiculo(linha);

					array[i++] = v;
				}

				file.close();

				return array;
			} catch (FileNotFoundException e) {
				throw new RuntimeException(e);
			}
		}
	}

	// Estrutura da Tabela Hash Direta com Reserva
	private Veiculo[] tabela;
	private int tamTab;
	private int tamReserva;
	private int numReserva;

	public HashReserva() {
		this.tamTab = 31;
		this.tamReserva = 19;
		this.tabela = new Veiculo[tamTab + tamReserva];
		this.numReserva = 0;
	}

	private int asciiModelo(String modelo) {
		int soma = 0;
		for (int i = 0; i < modelo.length(); i++) {
			soma += (int) modelo.charAt(i);
		}
		return soma;
	}

	private int hash(String modelo) {
		return asciiModelo(modelo) % tamTab;
	}

	// INSERIR
	public void inserir(Veiculo x) {
		if (x == null || x.modelo == null) return;

		// Evita inserir chave duplicada
		if (buscarPosicao(x.modelo) != -1) return;

		int pos = hash(x.modelo);

		if (tabela[pos] == null) {
			tabela[pos] = x;
		} else if (numReserva < tamReserva) {
			tabela[tamTab + numReserva] = x;
			numReserva++;
		} else {
			System.out.println(x.modelo);
		}
	}

	// PESQUISAR
	private int buscarPosicao(String str) {
		int pos = hash(str);

		if (tabela[pos] != null && tabela[pos].modelo.equals(str)) {
			return pos;
		}

		for (int i = 0; i < numReserva; i++) {
			int posReserva = tamTab + i;
			if (tabela[posReserva] != null && tabela[posReserva].modelo.equals(str)) {
				return posReserva;
			}
		}

		return -1;
	}

	public boolean pesquisar(String str) {
		int pos = buscarPosicao(str);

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

		// Instanciar e popular tabela hash de acordo com a entrada de pub.in
		HashReserva hash = new HashReserva();

		Scanner scanner = new Scanner(System.in);

		int id;

		do {
			id = scanner.nextInt();

			if (id != -1) {
				for (int i = 0; i < veiculos.length; i++) {
					if (veiculos[i] != null && veiculos[i].getId() == id) {
						hash.inserir(veiculos[i]);
						break;
					}
				}
			}
		} while (id != -1);

		scanner.nextLine(); // Limpar buffer do scanner

		// Pesquisar na tabela hash de acordo com a entrada de pub.in
		String modelo;
		while (!(modelo = scanner.nextLine()).equals("FIM")) {
			hash.pesquisar(modelo);
		}

		scanner.close();
	}
}
