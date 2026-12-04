class Reserva < ActiveRecord::Base
	belongs_to :aula
	belongs_to :usuario
	
	attr_accessor :numero_aula, :edificio
	
	validates_presence_of :numero_aula, :edificio, :asignatura
	validates_presence_of :aula_id, :message => 'El numero de aula o el edificio son incorrectos'
	validate :aula_must_exist
	
	private
		def aula_must_exist
  		errors.add(:aula_id, "El aula Introducida no es valida") if aula_id && aula.nil?
		end
		
end
