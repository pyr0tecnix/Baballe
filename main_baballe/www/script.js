/*Au chargement de la page on récupère les données*/

/*Ces deux variables permettent de caluculer
le nombred d'états à ajouter ou supprimer*/
var nombreEtatSave = 1;
var nombreEtatCourrant = 0;

function launchJsonRequest() {
  console.log("STACK - launchJsonRequest");
  setFormDisplay(0, 1);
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
}


function ajouterEtat() {
  console.log("STACK - ajouterEtat");
  setFormDisplay(nombreEtatSave, nombreEtatCourrant);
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
function setFormDisplay(debut, nombreEtat) {
  console.log("STACK - setFormDisplay");
  var _form = document.querySelector("#modifier_script");
  console.log(nombreEtat);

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

    /*Délai avant activation*/
    var _divDelay_class = document.createAttribute("class");
    _divDelay_class.value = "three columns";
    _divDelay.setAttributeNode(_divDelay_class);
    _html = "<label for=\"baballe_state_delay\">Delai (en ms)</label>";
    _html += "<input type=\"text\" class=\"u-full-width\" id=\"baballe_state_delay\">";
    _divDelay.innerHTML = _html;
    _divRowForm.appendChild(_divDelay);
    _form.appendChild(_divRowForm);

    /*Durée de l'activation*/
    var _divTime_class = document.createAttribute("class");
    _divTime_class.value = "three columns";
    _divTime.setAttributeNode(_divTime_class);
    _html = "<label for=\"baballe_state_time\">Temps (en ms)</label>";
    _html += "<input type=\"text\" class=\"u-full-width\" id=\"baballe_state_time\">";
    _divTime.innerHTML = _html;
    _divRowForm.appendChild(_divTime);
    _form.appendChild(_divRowForm);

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
  }
  /*Bouton de validation du formulaire*/
  _html = "<input class=\"button-primary\" type=\"submit\" value=\"Enregistrer\">";
  var _submit = document.createElement("submit");
  _submit.innerHTML = _html;
  _submit.type = "submit";
  _form.appendChild(_submit);
  console.log(_form);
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
