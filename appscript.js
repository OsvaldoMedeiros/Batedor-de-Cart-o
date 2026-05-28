function doGet(e){
	let cartao = e.parameter.cartao;

	if(!cartao){
		return ContentService.createTextOutput("Ta faltando o cartao");
	}
	
	let planilhaId1 = "negociodolink1";

	let historico = SpreadsheetApp.openById(planilhaId1).getSheetByName("historico");
	let registro =  SpreadsheetApp.openById(planilhaId1).getSheetByName("registro");
	
	let dadoregistro = registro.getDataRange().getValues();
	
	let nome = "Desconhecido";

	for(let i=0; i<dadoregistro.length;i++){
		if(cartao == dadoregistro[i][0]){
			nome = dadoregistro[i][1];
			break;
		}	
	}

	
	historico.appendRow([
		cartao,
		nome,
		new Date()
	]) 

	return ContentService.createTextOutput("Sucesso");
}
