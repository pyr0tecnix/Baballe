/*Au chargement de la page on récupère les données*/


/*TODO : Ajouter la possibilité de chaîner les états*/
/*Ces deux variables permettent de caluculer
le nombre d'états à ajouter ou supprimer*/
var ancienNombreEtat = 1;
var nouveauNombreEtat = 1;

function launchJsonRequest() {
  console.log("STACK - launchJsonRequest");
  setFormDisplay(0, 1);
  addEventListener();
  /*Récupération du script*/
  getData("script");
}

function addEventListener() {
  /*Ajout d'un listener sur la modification du nombre d'état*/
  var _textBoxNumberState = document.querySelector("#baballe_state_number_button");
  _textBoxNumberState.addEventListener("click", function(event){
    nouveauNombreEtat = document.querySelector("#baballe_state_number").value;
    if((ancienNombreEtat - nouveauNombreEtat) > 0) {
      supprimerEtat();
    }
    else if ((ancienNombreEtat - nouveauNombreEtat) < 0) {
      ajouterEtat();
    }
  });
  /*Ajout d'un listener pour gérer la soumission du formulaire*/
  var _form = document.querySelector("#modifier_script");
  _form.addEventListener("submit", function(event){
    /*Annule la soumission classique du formulaire*/
    event.preventDefault();
    formEnregistrerScript();
  });
  /*Ajout d'un listener pour l'exportation du script*/
  var _exportButton = document.querySelector("#export_script");
  _exportButton.addEventListener("click", function(event){
    exportScript();
  });
  /*Ajout d'un listener pour l'importation du script*/
  var _importButton = document.querySelector("#import_script");
  _importButton.addEventListener("click", function(event){
    event.preventDefault();
    document.querySelector("#hiddenfile").click();
    importScript();
  });
}

function ajouterEtat() {
  console.log("STACK - ajouterEtat");
  nouveauNombreEtat = document.querySelector("#baballe_state_number").value;
  setFormDisplay(ancienNombreEtat, nouveauNombreEtat);
  ancienNombreEtat = nouveauNombreEtat;
}

function supprimerEtat() {
  console.log("STACK - supprimerEtat");
  nouveauNombreEtat = document.querySelector("#baballe_state_number").value;
  var _parent = document.querySelector("#modifier_script");
  console.log('Ancien nombre : ', ancienNombreEtat);
  console.log('Nouveau nombre : ', nouveauNombreEtat);
  for(cpt_suppression = ancienNombreEtat; (cpt_suppression - nouveauNombreEtat) > 0; cpt_suppression--){
    var _child = document.getElementById(cpt_suppression);
    _parent.removeChild(_child);
  }
  ancienNombreEtat = nouveauNombreEtat;
}

/*Génération dynamique des champs du formulaire*/
function setFormDisplay(debut, nombreEtat) {
  console.log("STACK - setFormDisplay");
  var _form = document.querySelector("#modifier_script");

  /*On ajoute les variables d'états*/
  for(cpt = debut; cpt < nombreEtat; cpt++) {

    var _divRowForm = document.createElement("div");
    var _divRowForm_class = document.createAttribute("class");
    var _divRowForm_id = document.createAttribute("id");
    _divRowForm_class.value = "row";
    _divRowForm.setAttributeNode(_divRowForm_class);
    _divRowForm_id.value = (parseInt(cpt) + 1).toString();
    _divRowForm.setAttributeNode(_divRowForm_id);

    var _divId = document.createElement("div");
    var _divDelay = document.createElement("div");
    var _divTime = document.createElement("div");
    var _divColor = document.createElement("div");
    var _divTransition = document.createElement("div");

    var _divId_class = document.createAttribute("class");
    _divId_class.value = "two columns";
    _divId.setAttributeNode(_divId_class);
    /*On ajoute les éléments à la classe*/

    /*Numéro de l'état*/
    var _html = "<label for=\"baballe_state_id\">Numéro de l'état</label>";
    /*On ajoute 1 pour l'affichage*/
    _html += "<input type=\"text\" class=\"u-full-width\" value=\"" + (parseInt(cpt) + 1).toString() + "\" readonly id=\"bsi_" + (parseInt(cpt) + 1).toString() + "\">";
    _divId.innerHTML = _html;
    _divRowForm.appendChild(_divId);
    _form.appendChild(_divRowForm);
    _form.insertBefore(_divRowForm, document.querySelector("#submit_form"));

    /*Délai avant activation*/
    var _divDelay_class = document.createAttribute("class");
    _divDelay_class.value = "two columns";
    _divDelay.setAttributeNode(_divDelay_class);
    _html = "<label for=\"baballe_state_delay\">Délai (en ms)</label>";
    _html += "<input type=\"text\" class=\"u-full-width\" id=\"bsd_" + (parseInt(cpt) + 1).toString() + "\" value = \"0\">";
    _divDelay.innerHTML = _html;
    _divRowForm.appendChild(_divDelay);
    _form.appendChild(_divRowForm);
    _form.insertBefore(_divRowForm, document.querySelector("#submit_form"));

    /*Durée de l'activation*/
    var _divTime_class = document.createAttribute("class");
    _divTime_class.value = "two columns";
    _divTime.setAttributeNode(_divTime_class);
    _html = "<label for=\"baballe_state_time\">Fondu (en ms)</label>";
    _html += "<input type=\"text\" class=\"u-full-width\" id=\"bst_" + (parseInt(cpt) + 1).toString() + "\" value = \"0\">";
    _divTime.innerHTML = _html;
    _divRowForm.appendChild(_divTime);
    _form.appendChild(_divRowForm);
    _form.insertBefore(_divRowForm, document.querySelector("#submit_form"));

    /*Couleur à activer*/
    var _divColor_class = document.createAttribute("class");
    _divColor_class.value = "two columns";
    _divColor.setAttributeNode(_divColor_class);
    _html = "<label for=\"baballe_state_color\">Etat</label>";
    _html += "<select class=\"u-full-width\" id=\"bsc_" + (parseInt(cpt) + 1).toString() + "\">";
    _html += "<option value=\"OFF\">OFF</option>";
    _html += "<option value=\"RED\">RED</option>";
    _html += "<option value=\"GREEN\">GREEN</option>";
    _html += "<option value=\"BLUE\">BLUE</option>";
    _html += "<option value=\"YELLOW\">YELLOW</option>";
    _html += "<option value=\"CYAN\">CYAN</option>";
    _html += "<option value=\"PINK\">PINK</option>";
    _html += "<option value=\"WHITE\">WHITE</option>";
    _html += "<option value=\"PURPLE\">PURPLE</option>";
    _html += "<option value=\"ORANGE\">ORANGE</option></select>";
    _divColor.innerHTML = _html;
    _divRowForm.appendChild(_divColor);
    _form.appendChild(_divRowForm);
    _form.insertBefore(_divRowForm, document.querySelector("#submit_form"));

    /*Transition automatique*/
    var _divTransition_class = document.createAttribute("class");
    _divTransition_class.value = "two columns";
    _divTransition.setAttributeNode(_divTransition_class);
    _html = "<label for=\"baballe_state_transition\">Transition automatique</label>";
    _html += "<input type=\"checkbox\" class=\"u-full-width\" id=\"bsch_" + (parseInt(cpt) + 1).toString() + "\" value = \"0\">";
    _divTransition.innerHTML = _html;
    _divRowForm.appendChild(_divTransition);
    _form.appendChild(_divRowForm);
    _form.insertBefore(_divRowForm, document.querySelector("#submit_form"));  }
  console.log(_form);
}

function formEnregistrerScript() {
  console.log("STACK - formEnregistrerScript");
  var _form = document.querySelector("#modifier_script");
  var formData = {};
  var date = new Date();

  formData["date"] = date.toDateString();
  formData["bsn"] = parseInt(document.querySelector("#baballe_state_number").value);
  var _etatDict = {};
  for(var cpt = 0; cpt < formData["bsn"]; cpt++) {
    var _etat = new Array(4);
    var _id = "_" + (cpt + 1).toString();
    _etat[0] = parseInt(document.querySelector("#bsd" + _id).value);
    _etat[1] = parseInt(document.querySelector("#bst" + _id).value);
    _etat[2] = document.querySelector("#bsc" + _id).selectedIndex;
    _etat[3] = (document.querySelector("#bsch" + _id).checked) ? 1:0;
    _etatDict[cpt] = _etat;
  }
  formData["etats"] = _etatDict;
  console.log(formData);
  console.log(JSON.stringify(formData));
  sendData(JSON.stringify(formData));

  /*Le return sert uniquement dans le cas de l'export du script pour l'enregistrement*/
  return JSON.stringify(formData);
}

function exportScript() {
  console.log("STACK - exportScript");
  var blob = new Blob([formEnregistrerScript()], {type: "application/json"});
  var url  = URL.createObjectURL(blob);
  var link = document.createElement("a");
  link.setAttribute("href", url);
  link.setAttribute("download", slugify("Baballe_script_" + new Date().toDateString()));
  document.body.appendChild(link); // Required for FF
  link.click();
}

function importScript(files) {
  console.log("STACK - importScript");
  var reader = new FileReader();
  reader.onload = onFileReadComplete;
  reader.readAsText(files[0]);
}

/*Initialisation du formulaire avec les données issues d'un import de script*/
function initForm(jsonScript) {
  console.log("STACK - initForm");
  console.log(jsonScript);
  var _jsonScript = JSON.parse(jsonScript);
  console.log(_jsonScript);
  /*Remise à zéro du formulaire*/
  document.querySelector("#baballe_state_number").value = nouveauNombreEtat;
  supprimerEtat();
  /*Génération du nombre d'états correspondants au script*/
  document.querySelector("#baballe_state_number").value = _jsonScript["bsn"];
  ajouterEtat();
  /*Remplissage des champs avec les données du script*/
  for(var cpt = 0; cpt < nouveauNombreEtat; cpt++) {
    var _id = (cpt +1).toString();
    /*Remplissage du délai*/
    document.querySelector("#bsd_" + _id).value = _jsonScript["etats"][cpt][0];
    /*Remplissage du fondu*/
    document.querySelector("#bst_" + _id).value = _jsonScript["etats"][cpt][1];
    /*Remplissage de la couleur*/
    document.querySelector("#bsc_" + _id).selectedIndex = _jsonScript["etats"][cpt][2];
    /*Remplissage de la transition automatique*/
    document.querySelector("#bsch_" + _id).checked = _jsonScript["etats"][cpt][3];
  }
}

/*Fonction appellée à la fin de la lecture du fichier de script*/
function onFileReadComplete(event) {
  console.log("STACK - importScript fin");
  console.log(event.target.result);
  initForm(event.target.result);
}

function slugify(text)
{
  if (text == "") {
    text = "defaut";
  }
  return text.toString().toLowerCase()
  .replace(/\s+/g, '-')
  .replace(/\-\-+/g, '-')
  .replace(/^-+/, '')
  .replace(/-+$/, '')
  .replace(/[ÀÁÂÃÄÅ]/g,"A")
  .replace(/[àáâãäå]/g,"a")
  .replace(/[ÈÉÊË]/g,"E")
  .replace(/[éêèë]/g,"e")
  .replace(/[ÏÎ]/g,"I")
  .replace(/[îï]/g,"i");
}


function sendData(request) {
  var xhr = getXMLHttpRequest();
  xhr.open('POST', encodeURI('setdata'));
  xhr.setRequestHeader('contentType', 'application/json');
  xhr.send(request);
}

function getData(request){
  var xhr = getXMLHttpRequest();
  xhr.open('POST', encodeURI('getdata'));
  xhr.setRequestHeader('contentType', 'application/json');
  xhr.onload = function(){
    try {
      if(xhr.status == 200) {
        initForm(xhr.responseText);
      }
    }
    catch(error) {
      console.log("Erreur de réception des données : " + error);
    }
  };
  xhr.send(request);
}

/*Fonction d'instanciation de l'objet XMLHttpRequest*/
function getXMLHttpRequest() {
  console.log("STACK - getXMLHttpRequest");
  var xhr = null;

  if (window.XMLHttpRequest || window.ActiveXObject) {
    if (window.ActiveXObject) {
      try {
        xhr = new ActiveXObject("Msxml2.XMLHTTP");
      } catch(e) {
        xhr = new ActiveXObject("Microsoft.XMLHTTP");
      }
    } else {
      xhr = new XMLHttpRequest();
    }
  } else {
    alert("Votre navigateur ne supporte pas l'objet XMLHTTPRequest...");
    return null;
  }

  return xhr;
}
