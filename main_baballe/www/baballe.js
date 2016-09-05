/*Au chargement de la page on récupère les données*/
function launchJsonRequest() {
  console.log("STACK - launchJsonRequest");
  getjSonFromBaballe("formulaire");
  /*Ajout d'un listener sur la soumission du formulaire de modification de la config*/
  var _form = document.querySelector("#modifier_config");
  _form.addEventListener("submit", function(event){
    /*Annule la soumission classique du formulaire*/
    event.preventDefault();
    formModifierConfig();
  });
}


function formModifierConfig() {
  console.log("STACK - formModifierConfig");
  var _form = document.querySelector("#modifier_config");
  var formData = {};
  var date = new Date();
  formData["date_fichier_config"] = date.toDateString();
  /*_form.length - 1 pour ne pas traiter le submit qui est le dernier élément du formulaire*/
  for(cpt = 0; cpt < _form.length - 1; cpt++) {
    if(_form.elements[cpt].type == "select-one") {
      if(_form.elements[cpt].id.indexOf("baballe_type") > -1) {
        formData[_form.elements[cpt].id] = _form.elements[cpt].selectedIndex.toString();
      }
      else{
        formData[_form.elements[cpt].id] = _form.elements[cpt].value;
      }
    }
    else if (_form.elements[cpt].type == "checkbox") {
      formData[_form.elements[cpt].id] = _form.elements[cpt].value == "on" ? 1 : 0;
    }
    else {
      formData[_form.elements[cpt].id] = _form.elements[cpt].value;
    }
  }
  console.log(formData);
  sendJsonToBaballe(JSON.stringify(formData));
}

/*Recevoir des données de l'ESP*/
function getjSonFromBaballe(request){
  console.log("STACK - getjSonFromBaballe");
  var xhr = getXMLHttpRequest();
  xhr.open('POST', encodeURI('getdata'));
  xhr.setRequestHeader('contentType', 'application/json');
  xhr.onload = function(){
    try {
      if(xhr.status == 200) {
        var data = JSON.parse(xhr.responseText);
        console.log(data);
        if(request.search("formulaire") >= 0) {handle_formulaire(data['formulaire']);}
      }
    }
    catch(error) {
      console.log("Erreur de réception des données de l'ESP : " + error);
    }
  };
  xhr.send(request);
}

/*Envoyer le formulaire à l'ESP*/
function sendJsonToBaballe(request) {
  console.log("STACK - sendJsonToBaballe");
  var xhr = getXMLHttpRequest();
  xhr.open('POST', encodeURI('setdata'));
  xhr.setRequestHeader('contentType', 'application/json');
  xhr.send(request);
}

/*Envoyer les commandes directes*/
function sendCommandToBaballe(request) {
  console.log("STACK - sendCommandToBaballe");
  var xhr = getXMLHttpRequest();
  xhr.open('POST', encodeURI('directCommand'));
  xhr.setRequestHeader('contentType', 'application/json');
  xhr.send(request);
}

/*Gestion de l'affichage*/

/*Fonction permettant d'initialiser les champs du formulaire avec les valeurs
de la configuration actuelle*/
function handle_formulaire(data) {
  console.log("STACK - handle_formulaire");
  for(let element in data) {
    if(data.hasOwnProperty(element)) {
      console.log(element, data[element]);
      try {
        console.log(document.querySelector("#" + element).type);
        if(document.querySelector("#" + element).type == "checkbox") {
          data[element] ? document.querySelector("#" + element).checked = true : document.querySelector("#" + element).checked = false;
        }
        // else if(document.querySelector("#" + element).type == "select-one") {
        //   if(document.querySelector("#" + element).id.indexOf("baballe_type") > -1) {
        //     document.querySelector("#" + element).selectedIndex = (parseInt(data[element]) - 1);
        //   }
          else {
            document.querySelector("#" + element).selectedIndex = parseInt(data[element]);
          }
        }
        else {
          document.querySelector("#" + element).value = data[element];
        }
      }
      catch (error) {
        console.log("Erreur de pré-remplissage du formulaire " + error);
      }
    }
  }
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
