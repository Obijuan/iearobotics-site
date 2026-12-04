require 'digest/sha1'

class Usuario < ActiveRecord::Base
	has_many :reservas, :dependent => :destroy
	
	USERS_TYPES = [
  [ "Administrador", "administrador" ],
  [ "Supervisor", "supervisor" ],
  [ "Usuario normal", "usuario normal"]
]

	validates_presence_of :nick, :nombre, :apellidos, :tipo_usuario
	validates_uniqueness_of :nick

  validate :hay_administrador
  
 	attr_accessor :password_confirmation
	validates_confirmation_of :password
	validate :password_no_en_blanco
  
  def self.authenticate(nick, password)
  	usuario = self.find_by_nick(nick)
  	if usuario
  		expected_password = encrypted_password(password,usuario.salt)
  		if usuario.hashed_password != expected_password
  			usuario = nil
  		end
  	end
  	usuario
  end
  
  def password
  	@password
  end
  
  def password=(pwd)
  	@password = pwd
  	return if pwd.blank?
  	create_new_salt
  	self.hashed_password = Usuario.encrypted_password(self.password,self.salt)
  end
  
  private
		def hay_administrador
			if (tipo_usuario == "administrador") then
				if not Usuario.find_by_tipo_usuario("administrador").nil? then
					errors.add(:tipo_usuario,"no puede haber mas de un usuario adminitrador")
				end
			end
		end
		
		def password_no_en_blanco
			errors.add(:password,"El campo password no puede quedar en blanco.") if hashed_password.blank?
		end
		
		def create_new_salt
			self.salt = self.object_id.to_s + rand.to_s
		end
		
		def self.encrypted_password(password,salt)
  		string_to_hash = password + "wibble" + salt
  		Digest::SHA1.hexdigest(string_to_hash)
  	end
end
