class AdminController < ApplicationController
  def login
  	if request.post?
 			usuario = Usuario.authenticate(params[:nick],params[:password])
 			if usuario
 				if usuario.autorizado
 					session[:usuario_id] = usuario.id
 					uri = session[:original_uri]
 					session[:original_uri] = nil
 					redirect_to(uri || {:controller => "reservas", :action => "index"})
 				else
 					flash.now[:notice] = "Usuario a la espera de ser autorizado"
 				end
 			else
 				flash.now[:notice] = "Nombre de usuario o password no validos"
 			end
 		end
  end

  def logout
  	session[:usuario_id] = nil
  	flash[:notice] = "Sesion finalizada"
  	redirect_to(:controller => :reservas, :action => :index)
  end
 
  def index
  end

end
