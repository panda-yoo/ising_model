import numpy as np
import matplotlib.pyplot as plt
import os

PATH_TO_DIR = './results'


def load_data():
    dat_file = os.listdir("./data")
    simulation_data = dict()
    simulation_parameters = dict()

    with open('./data/parameters.dat', "r") as para_file:
        simulation_parameters = dict()
        for line in para_file:
            line_split = line.split(':')
            simulation_parameters[line_split[0]] = float(line_split[-1][:-1])

    for file in dat_file:

        match file[:-4].split('_')[-1]:
            case 'lattice':
                path_to_data = os.path.join("data", file)
                simulation_data[file[:-4]] = np.genfromtxt(path_to_data, delimiter=' ')

            case 'Energy':
                path_to_data = os.path.join("data", file)
                simulation_data[file[:-4]] = np.genfromtxt(path_to_data, delimiter=' ')

            case 'Magnetization':
                path_to_data = os.path.join("data", file)
                simulation_data[file[:-4]] = np.genfromtxt(path_to_data, delimiter=' ')

    return [simulation_data, simulation_parameters]


def plot_lattice_evolution():
    simulation_data, simulation_parameters = load_data()
    fig, ax = plt.subplots(nrows=1, ncols=3)
    ax = ax.flatten()

    # ['final_metropolis_lattice', 'final_wolff_lattice', 'initial_lattice', 'metropolis_Energy', 'wolff_Energy']
    ax[0].imshow(simulation_data['initial_lattice'])
    ax[0].set_title('initial_lattice')

    ax[1].imshow(simulation_data['final_metropolis_lattice'])
    ax[1].set_title('final_metropolis_lattice')

    ax[2].imshow(simulation_data['final_wolff_lattice'])
    ax[2].set_title('final_wolff_lattice')
    plt.tight_layout()
    fig.savefig(f'.//{PATH_TO_DIR}//plot_lattice.png')


def plot_energy_evolution():
    simulation_data, simulation_parameters = load_data()
    fig, ax = plt.subplots(nrows=2, ncols=1)
    ax = ax.flatten()

    # ['final_metropolis_lattice', 'final_wolff_lattice', 'initial_lattice', 'metropolis_Energy', 'wolff_Energy']
    x = simulation_data['metropolis_Energy'][:, 0]
    y = simulation_data['metropolis_Energy'][:, 1]
    ax[0].plot(x, y)
    ax[0].set_title('metropolis_Energy')

    x = simulation_data['wolff_Energy'][:, 0]
    y = simulation_data['wolff_Energy'][:, 1]
    ax[1].plot(x, y)
    ax[1].set_title('wolff_Energy')

    plt.tight_layout()
    fig.savefig(f'.//{PATH_TO_DIR}//plot_energy.png')


def plot_magnetization_evolution():
    simulation_data, simulation_parameters = load_data()
    total_lattice_pts = simulation_parameters['Lattice size'] * simulation_parameters['Lattice size']
    fig, ax = plt.subplots(nrows=2, ncols=1)
    ax = ax.flatten()

    # ['final_metropolis_lattice', 'final_wolff_lattice', 'initial_lattice', 'metropolis_Energy', 'wolff_Energy']
    x = simulation_data['metropolis_Magnetization'][:, 0]
    y = simulation_data['metropolis_Magnetization'][:, 1] / total_lattice_pts
    ax[0].plot(x, y)
    ax[0].set_title('metropolis_Magnetization')

    x = simulation_data['wolff_Magnetization'][:, 0]
    y = simulation_data['wolff_Magnetization'][:, 1] / total_lattice_pts
    ax[1].plot(x, y)
    ax[1].set_title('wolff_Magnetization')

    plt.tight_layout()
    fig.savefig(f'.//{PATH_TO_DIR}//plot_magnetization.png')

#
# def calculate_qunatites():
#     simulation_data, simulation_parameters = load_data()
#     BJ = simulation_parameters['Beta * J (Beta_J)']
#     size = simulation_parameters['Lattice size']
#
#     metropolis_Energy = simulation_data['metropolis_Energy']
#     metropolis_Magnetization = simulation_data['metropolis_Magnetization']
#
#
#     wolff_Energy = simulation_data['wolff_Energy']
#     wolff_Magnetization = simulation_data['wolff_Magnetization']
#
#     burn = int(0.2 * metropolis_Energy.shape[0])
#
#     # Magnetization (M)/per spin(N)
#     # magnetization = (magnetization_array[burn:]) / state.size
#
#     # Average Energy (<E/J> (unitless))
#     avg_metropolis_Energy = np.mean(metropolis_Energy[burn:])
#     avg_wolff_Energy = np.mean(wolff_Energy[burn:])
#
#     # Heat Capacity is C/k^2
#     specific_heat = ((BJ ** 2) * (np.mean(avg_metropolis_Energy[burn:] ** 2) - avg_metropolis_Energy ** 2)
#                      ) / size
#     # Susceptibility in <chi *(J/K)> units
#     susceptibility = BJ * (np.mean(magnetization ** 2) - np.mean(magnetization) ** 2)
#
#     # Heat Capacity is C/k^2
#     specific_heat = ((BJ ** 2) * (np.mean(avg_metropolis_Energy[burn:] ** 2) - avg_metropolis_Energy ** 2)
#                      ) / size
#     # Susceptibility in <chi *(J/K)> units
#     susceptibility = BJ * (np.mean(magnetization ** 2) - np.mean(magnetization) ** 2)


if __name__ == "__main__":
    plot_lattice_evolution()
    plot_energy_evolution()
    plot_magnetization_evolution()
