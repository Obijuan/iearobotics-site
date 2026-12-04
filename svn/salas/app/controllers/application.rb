# Filters added to this controller apply to all controllers in the application.
# Likewise, all the methods added will be available for all controllers.

class ApplicationController < ActionController::Base
	layout "reservas"
#	before_filter :authorize, :except => [:login]
  helper :all # include all helpers, all the time

  # See ActionController::RequestForgeryProtection for details
  # Uncomment the :secret if you're not using the cookie session store
  protect_from_forgery :secret => '5a382bb14fbd2b1881a8ccbf079e6c8d'
  
  # See ActionController::Base for details 
  # Uncomment this to filter the contents of submitted sensitive data parameters
  # from your application log (in this case, all fields with names like "password"). 
  # filter_parameter_logging :password
  
  
  protected
  	def authorize
  		usuario = Usuario.find_by_id(session[:usuario_id])
  		if not usuario
  			flash[:notice] = "Inicie su sesion"
  			redirect_to :controller => 'admin', :action => 'login'
  		end
  	end
end
