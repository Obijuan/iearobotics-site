class CreateReservas < ActiveRecord::Migration
  def self.up
    create_table :reservas do |t|
      t.integer :aula_id
      t.integer :usuario_id
      t.string :profesor
      t.string :asignatura
      t.timestamp :fecha
      t.time :hora_fin
      t.boolean :repeticion
      t.date :fecha_fin
      t.boolean :definitivo
      t.integer :idrepeticiones

      t.timestamps
    end
  end

  def self.down
    drop_table :reservas
  end
end
