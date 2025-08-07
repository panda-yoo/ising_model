import numpy as np
import matplotlib.pyplot as plt
import os


def load_data():
    dat_file = os.listdir("./data")
    simulation_data = dict()
    for file in dat_file:

        match file[:-4].split('_')[-1]:
            case 'lattice':
                path_to_data = os.path.join("data", file)
                simulation_data[file[:-4]] = np.genfromtxt(path_to_data, delimiter=' ')

            case 'Energy':
                path_to_data = os.path.join("data", file)
                simulation_data[file[:-4]] = np.genfromtxt(path_to_data, delimiter=' ')
    return simulation_data


def plot_lattice_evolution():
    simulation_data = load_data()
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
    fig.savefig('plot_lattice.png')


def plot_energy_evolution():
    simulation_data = load_data()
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
    fig.savefig('plot_energy.png')


if __name__ == "__main__":
    plot_lattice_evolution()
    plot_energy_evolution()
