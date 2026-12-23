/*
 * SPDX-FileCopyrightText: 2010-2026 WPS S.R.L.
 *
 * SPDX-License-Identifier: EUPL-1.2
 */

function checkForm(parameter) 
{ 
 var i=0;
   for (i=0; i<document.forms[parameter].elements.length; ++i) 
      if(document.forms[parameter].elements[i].value == "") 
         { 
        	 alert("Some fields are empty!"); 
	         document.forms[parameter].elements[i].focus(); 
        	 return false; 
         } 
   return true;  
}

function CheckMail()
{
	var field = (document.registration || document.profile).Email;

	if (/^[^\s@]+@[^\s@]+\.[^\s@]{2,}$/.test(field.value))
		return true;

	alert("Enter a valid e-mail address!");
	field.focus();
	return false;
}
