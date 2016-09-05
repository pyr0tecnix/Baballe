/*Au chargement de la page on récupère les données*/
function launchJsonRequest() {
  console.log("STACK - launchJsonRequest");
  /*Ajout d'un listener sur la modification du nombre d'état*/
  var _textBoxNumberState = document.querySelector("#baballe_state_number_button");
  _textBoxNumberState.addEventListener("click", function(event){
    setFormDisplay();
  });
}

/**/
function setFormDisplay() {
  console.log("STACK - setFormDisplay");
  var _divForm = document.querySelector("#div_form");
  var nombreEtat = document.querySelector("#baballe_state_number").value;
  console.log(nombreEtat);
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
