/*Au chargement de la page on récupère les données*/

/*Ces deux variables permettent de caluculer
le nombred d'états à ajouter ou supprimer*/
var nombreEtatSave = 1;
var nombreEtatCourrant = 0;

function launchJsonRequest() {
  console.log("STACK - launchJsonRequest");
  setFormDisplay(0, 1, true);
  /*Ajout d'un listener sur la modification du nombre d'état*/
  var _textBoxNumberState = document.querySelector("#baballe_state_number_button");
  _textBoxNumberState.addEventListener("click", function(event){
    nombreEtatCourrant = document.querySelector("#baballe_state_number").value;
    if(nombreEtatSave > nombreEtatCourrant) {
      supprimerEtat();
    }
    else if (nombreEtatSave < nombreEtatCourrant) {
      ajouterEtat();
    }
    nombreEtatSave = nombreEtatCourrant;
  });
  var _form = document.querySelector("#modifier_script");
  _form.addEventListener("submit", function(event){
    /*Annule la soumission classique du formulaire*/
    event.preventDefault();
    formEnregistrerScript();
  });
}


function ajouterEtat() {
  console.log("STACK - ajouterEtat");
  setFormDisplay(nombreEtatSave, nombreEtatCourrant, false);
  console.log(nombreEtatCourrant, nombreEtatSave);

}

function supprimerEtat() {
  console.log("STACK - supprimerEtat");
  var _parent = document.querySelector("#modifier_script");
  console.log(nombreEtatCourrant, nombreEtatSave);
  for(cpt = nombreEtatCourrant; cpt < nombreEtatSave; cpt++){
    var _child = document.getElementById("state_" + cpt);
    _parent.removeChild(_child);
  }
}

/*Affichage dynamique des champs du formulaire*/
function setFormDisplay(debut, nombreEtat, firstCall) {
  console.log("STACK - setFormDisplay");
  var _form = document.querySelector("#modifier_script");

  /*On ajoute les variables d'états*/
  for(cpt = debut; cpt < nombreEtat; cpt++) {
    var _divRowForm = document.createElement("div");
    var _divRowForm_class = document.createAttribute("class");
    var _divRowForm_id = document.createAttribute("id");
    _divRowForm_class.value = "row";
    _divRowForm.setAttributeNode(_divRowForm_class);
    _divRowForm_id.value = "state_" + cpt;
    _divRowForm.setAttributeNode(_divRowForm_id);

    var _divId = document.createElement("div");
    var _divDelay = document.createElement("div");
    var _divTime = document.createElement("div");
    var _divColor = document.createElement("div");

    var _divId_class = document.createAttribute("class");
    _divId_class.value = "three columns";
    _divId.setAttributeNode(_divId_class);
    /*On ajoute les éléments à la classe*/

    /*Numéro de l'état*/
    var _html = "<label for=\"baballe_state_id\">Numéro de l'état</label>";
    _html += "<input type=\"text\" class=\"u-full-width\" value=\"" + cpt + "\" readonly id=\"baballe_state_id\">";
    _divId.innerHTML = _html;
    _divRowForm.appendChild(_divId);
    _form.appendChild(_divRowForm);
    _form.insertBefore(_divRowForm, _form.firstChild);

    /*Délai avant activation*/
    var _divDelay_class = document.createAttribute("class");
    _divDelay_class.value = "three columns";
    _divDelay.setAttributeNode(_divDelay_class);
    _html = "<label for=\"baballe_state_delay\">Delai (en ms)</label>";
    _html += "<input type=\"text\" class=\"u-full-width\" id=\"baballe_state_delay\" value = 0>";
    _divDelay.innerHTML = _html;
    _divRowForm.appendChild(_divDelay);
    _form.appendChild(_divRowForm);
    _form.insertBefore(_divRowForm, _form.firstChild);

    /*Durée de l'activation*/
    var _divTime_class = document.createAttribute("class");
    _divTime_class.value = "three columns";
    _divTime.setAttributeNode(_divTime_class);
    _html = "<label for=\"baballe_state_time\">Temps (en ms)</label>";
    _html += "<input type=\"text\" class=\"u-full-width\" id=\"baballe_state_time\" value = 0>";
    _divTime.innerHTML = _html;
    _divRowForm.appendChild(_divTime);
    _form.appendChild(_divRowForm);
    _form.insertBefore(_divRowForm, _form.firstChild);

    /*Couleur à activer*/
    var _divColor_class = document.createAttribute("class");
    _divColor_class.value = "three columns";
    _divColor.setAttributeNode(_divColor_class);
    _html = "<label for=\"baballe_state_color\">Etat</label>";
    _html += "<select class=\"u-full-width\" id=\"baballe_state_color\">";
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
    _form.insertBefore(_divRowForm, _form.firstChild);

  }

  console.log(_form);
}

function formEnregistrerScript() {
  console.log("STACK - formEnregistrerScript");
  var _form = document.querySelector("#modifier_script");
  var formData = {};
  var date = new Date();
  formData["date_fichier_config"] = date.toDateString();
  formData["baballe_script_name"] = slugify(document.querySelector("#baballe_script_name").value);
  formData["baballe_script_loop"] = document.querySelector("#baballe_script_loop").value;
  formData["baballe_state_number"] = document.querySelector("#baballe_state_number").value;
  var _etatDict = {};
  var _etat = {};

  /*On parcourt toutes les lignes */
  for (cpt_rows = 0; cpt_rows < _form.querySelectorAll("div.row").length; cpt_rows++){
    var _row = _form.querySelectorAll("div.row")[cpt_rows];
    _etat = {};
    /*On parcourt tout les divs de la ligne*/
    for(cpt_divs = 0; cpt_divs < _row.querySelectorAll("div").length; cpt_divs++){
      var _div = _row.querySelectorAll("div")[cpt_divs];
      /*On parcourt tout les éléments*/
      for(cpt_element = 0; cpt_element < _div.childNodes.length; cpt_element++){
          if(_div.childNodes[cpt_element].type == "select-one") {
            _etat[_div.childNodes[cpt_element].id.toString()] = _div.childNodes[cpt_element].value;
          }
          if(_div.childNodes[cpt_element].type == "text") {
            _etat[_div.childNodes[cpt_element].id.toString()] = _div.childNodes[cpt_element].value;
          }
        }
      }
       _etatDict["state_" + cpt_rows] = _etat;
    }
    console.log(_etatDict);
    formData["etats"] = _etatDict;
    console.log(formData);
    console.log(JSON.stringify(formData));

  }
  /*_form.length - 1 pour ne pas traiter le submit qui est le dernier élément du formulaire*/
  // for(cpt = 0; cpt < _form.length - 1; cpt++) {
  //   var _etat = [];
  //   if(_form.elements[cpt].type == "select-one") {
  //     _etat.push(_form.elements[cpt].id, _form.elements[cpt].value);
  //   }
  //   else {
  //     _etat.push(_form.elements[cpt].id, _form.elements[cpt].value);
  //   }
  //   console.log(_etat);
  //   _etatDict.push("state_" + cpt, "_etat");
  // }
  // console.log(_etatDict);
  // // formData["baballe_script_etat"] = _etat;
  // console.log(formData);
  // // sendJsonToBaballe(JSON.stringify(formData));
// }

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
