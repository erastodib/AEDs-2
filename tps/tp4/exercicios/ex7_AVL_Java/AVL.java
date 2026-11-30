import java.io.File;
import java.io.FileNotFoundException;
import java.util.Scanner;

public class AVL {

	private static class Data{
		private int ano;
		private int mes;
		private int dia;

		public void parseData(String dataStr){
			if (dataStr != null && !dataStr.isEmpty()){
				String[] partes = dataStr.split("-");

				if (partes.length == 3){
					this.ano = Integer.parseInt(partes[0]);
					this.mes = Integer.parseInt(partes[1]);
					this.dia = Integer.parseInt(partes[2]);
				}
			}
		}

		public String format(){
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
		public int getId(){return this.id;}
		public String getMarca(){return this.marca;}
		public String getModelo(){return this.modelo;}
		public int getAno(){return this.ano;}
		public String getCategoria(){return this.categoria;}
		public String getCombustivel(){return this.combustivel;}
		public int getCilindros(){return this.cilindros;}
		public float getCilindrada(){return this.cilindrada;}
		public String getTransmissao(){return this.transmissao;}
		public String getTracao(){return this.tracao;}
		public float getConsumoCidade(){return this.consumoCidade;}
		public float getConsumoEstrada(){return this.consumoEstrada;}
		public float getCo2(){return this.co2;}
		public boolean getTurbo(){return this.turbo;}
		public Data getDataRegistro(){return this.dataRegistro;}

		public void parseVeiculo(String strVeiculo){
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

		public String format(){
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

	private static class LeitorCSV{
		Veiculo[] lerCSV(String path){
			Veiculo[] array = new Veiculo[512];
			int i = 0;

			try{
				
				Scanner file = new Scanner(new File(path));

				file.nextLine();

				while (file.hasNextLine()){
					String linha = file.nextLine();
					Veiculo v = new Veiculo();
					v.parseVeiculo(linha);

					array[i++] = v;
				}

				file.close();

				return array;
			} catch (FileNotFoundException e){
				throw new RuntimeException(e);
			}
		}
	}

	// Estrutura e construtor da classe No
	private static class No {
		Veiculo veiculo;
		No esq, dir;
		int lvl; // altura: null = -1, folha = 0

		No(Veiculo veiculo){
			this.veiculo = veiculo;
			esq = dir = null;
			lvl = 0;
		}
	}

	// Declaracao da raiz
	
	private No raiz;
	
	private static int getLvl(No n){
		return (n == null) ? -1 : n.lvl;
	}

	private static void setLvl(No n){
		if (n != null)
			n.lvl = 1 + Math.max(getLvl(n.esq), getLvl(n.dir));
	}

	// FB = altura(dir) - altura(esq)
	private static int getFB(No n){
		return (n == null) ? 0 : getLvl(n.dir) - getLvl(n.esq);
	}

	public AVL(){
		raiz = null;
	}

	// INSERIR
	public void inserir(Veiculo x){raiz = inserir(x, raiz);}

	private No inserir(Veiculo x, No n){
		if (n == null)
			return new No(x);

		int tmp = comparar(x.modelo, n.veiculo.modelo);
		if (tmp < 0)
			n.esq = inserir(x, n.esq);
		else if (tmp > 0)
			n.dir = inserir(x, n.dir);
		
		// A lógica ignora elementos duplicados, como pedido no enunciado

		return balancear(n);
	}

	// BALANCEAR
	private No balancear(No n){
		if (n == null) return null;

		int fb = getFB(n);

		if (fb > 1){ //desbalanceada à direita
			if (getFB(n.dir) < 0) // dir-esq
				n.dir = rotacionarDir(n.dir);

			n = rotacionarEsq(n);
		} else if (fb < -1){ //desbalanceada à esquerda
			if (getFB(n.esq) > 0) //esq-dir
				n.esq = rotacionarEsq(n.esq);

			n = rotacionarDir(n);
		} else {
			setLvl(n);
		}

		return n;
	}

	// ROTAÇÕES
	private No rotacionarEsq(No n){
		No nDir = n.dir;
		No nDirEsq = nDir.esq;

		nDir.esq = n;
		n.dir = nDirEsq;

		setLvl(n);
		setLvl(nDir);

		return nDir;
	}

	private No rotacionarDir(No n){
		No nEsq = n.esq;
		No nEsqDir = nEsq.dir;

		nEsq.dir = n;
		n.esq = nEsqDir;

		setLvl(n);
		setLvl(nEsq);

		return nEsq;
	}

	// PESQUISAR (ITERATIVO)	
	public boolean pesquisar(String str){
		No n = raiz;
		System.out.print("raiz ");

		while(n != null){
			int tmp = comparar(str, n.veiculo.modelo);

			if (tmp == 0){
				System.out.println("SIM");
				return true;
			} else if (tmp < 0){
				n = n.esq;
				System.out.print("esq ");
			} else { 
				n = n.dir;
				System.out.print("dir ");
			}
		}
		System.out.println("NAO");
		return false;
	}


	// Método auxiliar que compara duas Strings lexicograficamente
	// Retorna um inteiro:
	// NEGATIVO	-> se A < B
	// POSITIVO 	-> se A > B
	// 0  		-> se A == B
	int comparar(String a, String b){
		return a.compareTo(b);
	}

	public void emOrdem(){emOrdem(raiz);}

	private void emOrdem(No n){
		if (n != null){
			emOrdem(n.esq);
			System.out.println(n.veiculo.format());
			emOrdem(n.dir);
		}
	}

	// ---------------------------------------------------------------------------------------
	// MAIN
	

	public static void main(String[] args){

		LeitorCSV leitor = new LeitorCSV();
		Veiculo[] veiculos = leitor.lerCSV("/tmp/veiculos.csv");


		// Instanciar e popular árvore de acordo com a entrada de pub.in
		AVL arvore = new AVL();

		Scanner scanner = new Scanner(System.in);

		int id;

		do {
			id = scanner.nextInt();

			if (id != -1){
				for (int i = 0; i < veiculos.length; i++){
					if (veiculos[i] != null && veiculos[i].getId() == id){
			
						arvore.inserir(veiculos[i]);
						break;
					}
				}
			}
		} while (id != -1);

		scanner.nextLine(); // Limpar buffer do scanner

		// Pesquisar na árvore de acordo com a entrada de pub.in

		String modelo;
		while (!(modelo = scanner.nextLine()).equals("FIM"))
			arvore.pesquisar(modelo);

		// Imprime os itens da árvore por caminhamento em ordem
		arvore.emOrdem();

		scanner.close();
			
	}
}

